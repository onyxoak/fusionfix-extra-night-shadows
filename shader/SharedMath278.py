"""Equivalent production-assembly sharing; no new GPU resources or records.

The numerical harness executes this generated assembly against the preserved
batch-two assembly, including sample coordinates and native filtering results.
"""
import re


def shared_filter(text):
    """Keep all sixteen native taps and the exact four-by-four reduction tree.

    ps_3_0 cannot index c# constants. A bounded shift register holds the eight
    original offset vectors instead. Two nested fixed repeats consume them in
    their original order. r12..r19 are dead across this native filter region;
    r26 is scratch. Production numerical checks also compare complete outputs.
    """
    if '      mul r21, c130.xyxy, r22\n' not in text:
        return text, dict(native_filter_shared=False)
    assert not re.search(r'\bi[34]\b', text)
    begin = text.index('      mul r21, c130.xyxy, r22\n')
    finish = text.index('    endif\n', begin)
    old = text[begin:finish]
    groups = re.findall(r'      dp4 r25\.([xyzw]), r24, -c110.x\n', old)
    assert groups == list('xyzw')
    final = old.splitlines()[-1]
    assert re.fullmatch(r'      dp4 r\d+\.[xyzw], r25, -c110.x', final)
    coord = re.search(r'mad_sat r21, r23, r20.y, (r\d+\.xyxy)', old).group(1)
    decode = re.search(r'dp2add r24.x, r24, (r\d+\.[xyzw]{4}), c110.w', old).group(1)
    depth = re.search(r'mad r24, (r\d+\.[xyzw]), c66.w, r24', old).group(1)
    new = ''.join(f'      mov r{12+n}, c{130+n}\n' for n in range(8))
    new += '''      rep i3
        rep i4
          mov r24.xy, r24.zwzw
          mul r21, r12.xyxy, r22
          add r23.xy, r21.xzxz, r21.ywyw
          mul r21, r12.zwzw, r22
          add r23.zw, r21.xzxz, r21.ywyw
'''
    new += f'''          mad_sat r21, r23, r20.y, {coord}
          mad r21, r21, c77.w, c77.xyxy
          texldl r26, r21.xyyy, s14
          dp2add r24.z, r26, {decode}, c110.w
          texldl r26, r21.zwww, s14
          dp2add r24.w, r26, {decode}, c110.w
'''
    new += ''.join(f'          mov r{12+n}, r{13+n}\n' for n in range(7))
    new += f'''        endrep
        mad r24, {depth}, c66.w, r24
        cmp r24, r24, c110.y, c110.w
        mov r25.xyz, r25.yzww
        dp4 r25.w, r24, -c110.x
      endrep
{final}
'''
    text = text.replace('    ps_3_0\n', '    ps_3_0\n    defi i3, 4, 0, 0, 0\n    defi i4, 2, 0, 0, 0\n', 1)
    text = text.replace(old, new, 1)
    return text, dict(native_filter_shared=True, native_taps=16,
                      native_reduction='four ordered dp4 groups then dp4',
                      original_filter=old, generated_filter=new)


def share_analytic(text):
    # Patch extraction leaves empty lines for comment-only additions. Normalize
    # whitespace before matching instruction sequences; the sealed reference
    # and assembled numerical comparison still authenticate the actual math.
    text = '\n'.join(line for line in text.splitlines() if line.strip())+'\n'
    # Identical yaw-space transforms are used by the tapered accepted vehicle
    # and the rounded prop box. Keep the different SDFs and their self/ground
    # rules; a rounded box is not a replacement for the tapered vehicle.
    start = text.index('    add r20.xyz, r15, -r18\n', text.index('    label l3\n'))
    end = text.index('    mul r17.y, r18.w, c189.x\n', start)
    transform = text[start:end]
    assert text.count(transform) == 2
    text = text.replace(transform, '    call l10\n')
    # This weighted projection has the same production operation order in
    # both bodies. Keep the prop-only denominator clamp in its own caller.
    projection = '''    rcp r25.x, r24.x
    rcp r25.y, r24.y
    rcp r25.z, r24.z
    mul r24.xyz, r21, r22
    dp3 r24.x, r24, r25
    mul r20.xyz, r22, r22
    dp3 r24.y, r20, r25
'''
    assert text.count(projection) == 2
    text = text.replace(projection, '    call l11\n')
    # Common ray reconstruction is called before car XY scaling and again
    # for the independent proxy path. Sharing must not reuse the scaled ray.
    first = text.index('          add r13.xy, vPos, c138.z\n')
    end = text.index('          mul r16.xy', first)
    reconstruction = text[first:end]
    assert text.count(reconstruction) == 2
    text = text.replace(reconstruction, '          call l12\n')
    # Leaves follow every caller, preserving the ps_3_0 call-order rule.
    text += ('    label l10\n'+transform+'    ret\n'
             '    label l11\n'+projection+'    ret\n'
             '    label l12\n'+reconstruction+'    ret\n')
    return text


def rewrite(text):
    text, receipt = shared_filter(text)
    text = share_analytic(text)
    text = compact_guards(text)
    text = share_box_distance(text)
    text = pack_yaw(text)
    text, receipt['shared_native_rotation'] = share_native_rotation(text)
    text, receipt['shared_projected_fetch'] = share_projected_fetch(text)
    text, receipt['shared_projected_scale'] = share_projected_scale(text)
    text = finish_shared_projection(text)
    text = pack_capsule_products(text)
    text = compact_car_marker(text)
    text = share_output_guard(text)
    text = pack_native_angles(text)
    text = fold_constant_self_policy(text)
    text, receipt = share_native_groups(text,receipt)
    text = predicate_shape_type(text)
    receipt['predicated_shape_type'] = True
    text = trim_packed_yaw(text)
    text = pack_ped_projection(text)
    text = share_car_smoothing(text)
    text = transpose_prop_bank(text)
    receipt['transposed_prop_bank'] = True
    text = inline_shape_kernels(text)
    text = clamp_count_guard(text)
    receipt['inlined_shape_kernels'] = True
    receipt['clamped_count_guard'] = True
    text,receipt = transpose_native_offsets(text,receipt)
    text = fold_main_guards(text)
    text = pack_ped_clamps(text)
    text = converge_shape_self_tail(text)
    text = pack_capsule_clamps(text)
    text = pack_car_fade(text)
    text = retain_car_dimensions(text)
    text,receipt['packed_scenery_flags'] = pack_scenery_flags(text)
    text = share_yaw_extents(text)
    text = share_pair_lengths(text)
    text = bound_marker_packet(text)
    text = retain_input_reciprocal(text)
    text = share_box_radius(text)
    text,receipt['shared_signed_rotation_basis'] = share_signed_rotation_basis(text)
    text = uniform_car_auxiliary(text)
    receipt['uniform_car_auxiliary'] = True
    text = predicate_inactive_factors(text)
    receipt['predicated_inactive_factors'] = True
    text,receipt['zero_add_angle_dots'] = zero_add_angle_dots(text)
    text,receipt['retained_native_one'] = retain_native_one(text)
    text,receipt['selected_projection_scale'] = select_projection_scale(text)
    text = keep_car_accumulator(text)
    receipt['independent_proxy_accumulator'] = True
    text = predicate_prop_admission(text)
    receipt['predicated_prop_admission'] = True
    text = pack_self_planes(text)
    receipt['packed_self_planes'] = True
    text = direct_uniform_taper(text)
    receipt['direct_uniform_taper'] = True
    text,receipt['packed_native_decode16'] = pack_native_decode16(text)
    text = guard_inactive_props344(text)
    text = direct_car_header344(text)
    text = pack_terminal_output344(text)
    receipt['predicated_prop_admission'] = False
    receipt['uniform_prop_guard344'] = True
    receipt['direct_car_header344'] = True
    receipt['packed_terminal_output344'] = True
    receipt['retained_input_reciprocal'] = True
    receipt['shared_box_radius'] = True
    receipt['bounded_marker_packet'] = True
    receipt['shared_yaw_extents'] = True
    receipt['shared_pair_lengths'] = True
    receipt['converged_shape_self_tail'] = True
    receipt['packed_capsule_clamps'] = True
    receipt['packed_car_fade'] = True
    receipt['retained_car_dimensions'] = True
    receipt['folded_main_guards'] = True
    receipt['packed_ped_clamps'] = True
    receipt['trimmed_yaw_move'] = True
    receipt['packed_ped_projection'] = True
    receipt['shared_car_smoothing'] = True
    receipt['shared_projection_finish'] = True
    receipt['packed_capsule_products'] = True
    receipt['compact_car_marker'] = True
    receipt['shared_output_guard'] = True
    receipt['packed_native_angles'] = True
    receipt['compact_guards'] = True
    receipt['shared_box_distance'] = True
    receipt['packed_yaw'] = True
    return text, receipt


def guard_inactive_props344(text):
    """Skip inactive shape math, retaining the exact ordered admission test.

    Every raster lane observes the same uploaded ordinal/count. The ordinal
    increment remains outside the guard, including unordered/rejected counts.
    This restores the reference subroutine's control flow and output order.
    """
    begin=text.index('    label l9\n');end=text.index('    label l2\n',begin)
    body=text[begin:end]
    assert body.count('    setp_lt p0.y, r13.x, r29.w\n')==1
    assert body.count('    (p0.y) min r31.w, r31.w, r24.y\n')==1
    tail='    add r13.x, r13.x, c138.y\n    ret\n'
    assert body.endswith(tail)
    body=body.replace('    setp_lt p0.y, r13.x, r29.w\n',
                      '    if_lt r13.x, r29.w\n',1)
    body=body.replace('    (p0.y) min r31.w, r31.w, r24.y\n',
                      '    min r31.w, r31.w, r24.y\n',1)
    body=body.removesuffix(tail)+'    endif\n'+tail
    return text[:begin]+body+text[end:]


def direct_car_header344(text):
    """The paired CPU upload places its existing decoded radius in C149.Y.

    The raw encoded header is consumed by DecodeCarAuxiliary before that local
    output lane is replaced. No packet/state/history mutation occurs. Both
    shader car parameters are therefore bit-identical without this copy.
    """
    line='          mov r12.y, c155.z\n'
    assert text.count(line)==1
    return text.replace(line,'',1)


def pack_terminal_output344(text):
    """Keep an immutable one in R17.X for the final alpha multiply.

    It is initialized by the existing W initialization (same instruction).
    Every helper write mask is authenticated before extending the output MUL.
    Alpha times positive one preserves finite bits, signed zero, infinities
    and the existing numerical contract's NaN classification.
    """
    start=text.index('    mov r17.w, c138.y\n')
    body=text[start:]
    writes=re.findall(r'^\s*(?:\([^\n]+\) )?\w+ r17(?:\.([xyzw]+))?,',body,re.M)
    assert all(mask is not None and 'x' not in mask for mask in writes),writes
    assert body.count('    mul oC0.xyz, r28, r17.w\n    mov oC0.w, r28.w\n')==1
    body=body.replace('    mov r17.w, c138.y\n','    mov r17.xw, c138.y\n',1)
    body=body.replace('    mul oC0.xyz, r28, r17.w\n    mov oC0.w, r28.w\n',
                      '    mul oC0, r28, r17.wwwx\n',1)
    return text[:start]+body


def pack_native_decode16(text):
    """Keep the heavy native fragment's exact two products and final +zero.

    The original positive raster-angle dot also writes Z. Native fetches write
    only XY, retaining that finite nonnegative witness. The original native
    flag CMP writes its two decode coefficients and a literal +zero into an
    otherwise dead vector. DP3 therefore performs precisely the old DP2ADD's
    two products, ordered sum and final +zero. It cannot multiply a texture
    channel by zero: arbitrary texture XY, including nonfinite values, retain
    their original classification. No sample, coordinate or reduction moves.
    """
    if '    if_ge c78.x, r6.z\n' in text:
        raise AssertionError('Expected the already selected projection scales')
    flag='    cmp r4.xy, -r1.x, c1.xzzw, c1.zxzw\n'
    if flag not in text:return text,False
    assert '    def c1, 1, 0.5, 0, ' in text
    angle='      dp3 r26.x, vPos_abs.xyxx, c4.xyzz\n'
    assert text.count(angle)==1
    assert re.search(r'^    def c4, 3, 4.27199984, 0, 0$',text,re.M)
    begin=text.index(flag)
    end=text.index('    mov r30.w, c76.x\n',begin)
    native=text[begin:end]
    # The old flag XY is read only by the four legacy native decodes. Its
    # other lanes still carry legacy coordinates and must remain untouched.
    reads=re.findall(r'^ +[^\n]*\br4(?:\.([xyzw]+))?[^\n]*$',native,re.M)
    assert reads  # Complete exact-use audits below retain every consumer.
    expected=[
        '    cmp r4.xy, -r1.x, c1.xzzw, c1.zxzw',
        '      mul r4.zw, -r22.xzzx, r20.y',
        '      mad_sat r2.xy, r4.zwzw, c3.w, r2',
        '      mad r4.zw, r9, c77.w, c77.xyxy',
        '      texldl r10, r4.zwzw, s14',
        '      dp2add r10.x, r10, r4, c1.z',
        '      dp2add r10.y, r11, r4, c1.z',
        '      dp2add r10.z, r9, r4, c1.z',
        '      dp2add r10.w, r2, r4, c1.z']
    assert [line for line in native.splitlines() if re.search(r'\br4\b',line)]==expected
    assert not re.search(r'\br29\b',native)
    assert not re.search(r'\br4\b',text[end:text.index('    label l3\n',end)])
    native=native.replace(flag,flag.replace('r4.xy','r29.xyz'),1)
    native=native.replace(angle,angle.replace('r26.x,','r26.xz,'),1)
    for dst,coord,lane in (('r10','r4.zwzw','x'),('r11','r2.zwzw','y'),
                           ('r9','r9','z'),('r2','r2','w')):
        old=f'      texldl {dst}, {coord}, s14\n      dp2add r10.{lane}, {dst}, r4, c1.z\n'
        new=f'      texldl r26.xy, {coord}, s14\n      dp3 r10.{lane}, r26, r29\n'
        assert native.count(old)==1
        native=native.replace(old,new,1)
    # These fetch destinations have no later coordinate or shading consumer.
    # Their four decoded results remain in the original ordered r10 lanes.
    assert not re.search(r'\br(?:9|10|11)\b',text[end:text.index('    label l3\n',end)])
    text=text[:begin]+native+text[end:]
    old='        texldl r26, r21.xyyy, s14\n        dp2add r24.w, r26, r4.xyyy, c110.w\n'
    new='        texldl r26.xy, r21.xyyy, s14\n        dp3 r24.w, r26, r29\n'
    assert text.count(old)==1
    text=text.replace(old,new,1)
    # Across the entire native entry and leaf, Z has exactly one producer;
    # the only other writes touch XY. Analytic scratch occurs afterwards.
    leaf=text[text.index('    label l13\n'):text.index('    label l14\n')]
    writes=re.findall(r'^ +\w+ r26(?:\.([xyzw]+))?,',native+leaf,re.M)
    assert writes.count('xz')==1
    assert all(mask is not None and ('z' not in mask or mask=='xz') for mask in writes)
    assert re.findall(r'^ +\w+ r29(?:\.([xyzw]+))?,',native+leaf,re.M)==['xyz']
    return text,True


def direct_uniform_taper(text):
    """Read the published uniform in the car's only taper consumer.

    c155.W is the same production binary32 value previously copied into
    r13.W. The MAD reads only one constant register; nothing can change this
    uniform between its old copy and the three car invocations.
    """
    copy='          mov r13.w, c155.w\n'
    taper='    mad r20.x, r25.z, r13.w, r20_abs.x\n'
    assert text.count(copy)==1 and text.count(taper)==1
    return text.replace(copy,'',1).replace(taper,
        '    mad r20.x, r25.z, c155.w, r20_abs.x\n',1)


def pack_self_planes(text):
    """Pack independent self-distance and ground-plane ADDs in free lanes.

    Keep each original binary32 addition and its operands in the original
    order. Only destinations and SIMD masks change. Both branches have
    finished using r20.X before publishing their self plane there.
    """
    assert text.count('    def c188, -0.600000024, 0, 0, 0\n')==1
    text=text.replace('    def c188, -0.600000024, 0, 0, 0\n',
                      '    def c188, -0.600000024, -0.100000001, 0, 0\n',1)
    old='''    add r20.w, r20.w, c188.x
    add r25.x, r21.z, r19.z
    add r25.x, r25.x, c186.w
    cmp r20.w, r25.x, r20.w, c138.y
'''
    new='''    add r20.x, r21.z, r19.z
    add r20.xw, r20, c188.yxxx
    cmp r20.w, r20.x, r20.w, c138.y
'''
    assert text.count(old)==1
    text=text.replace(old,new,1)
    assert text.count('    def c139, 0, 0.1, 0, 0\n')==1
    assert re.findall(r'\bc139(?:\.([xyzw]+))?\b',text)==['','y']
    text=text.replace('    def c139, 0, 0.1, 0, 0\n',
                      '    def c139, 0.15, 0.1, 0, -0.1\n',1)
    begin=text.index('    label l9\n');end=text.index('    label l2\n',begin)
    body=text[begin:end]
    for old,new in (
        ('    min r25.x, r18.z, r19.z\n','    min r20.x, r18.z, r19.z\n'),
        ('    add r25.x, r18.z, -r19.w\n','    add r20.x, r18.z, -r19.w\n'),
        ('''    add r20.w, r20.w, -c139.y
    add r25.x, r25.x, c140.z
    add r25.x, r15.z, -r25.x
    cmp r20.w, r25.x, r20.w, c138.y
''', '''    add r20.xw, r20, c139
    add r20.x, r15.z, -r20.x
    cmp r20.w, r20.x, r20.w, c138.y
''')):
        assert body.count(old)==1
        body=body.replace(old,new,1)
    return text[:begin]+body+text[end:]


def predicate_prop_admission(text):
    """Retain the ordered ordinal/count test at the only factor publication.

    Inactive records may execute private analytic scratch work. No helper
    writes p0.Y, the ordinal increment remains unconditional, and the single
    predicated MIN preserves the accumulator bit for bit on rejection.
    """
    begin = text.index('    label l9\n')
    end = text.index('    label l2\n', begin)
    body = text[begin:end]
    old = '    if_lt r13.x, r29.w\n'
    tail = '    endif\n    add r13.x, r13.x, c138.y\n    ret\n'
    factor = '    min r31.w, r31.w, r24.y\n'
    assert body.count(old) == 1 and body.endswith(tail)
    assert body.count(factor) == 1
    body = body.replace(old, '    setp_lt p0.y, r13.x, r29.w\n', 1)
    body = body.replace(factor, '    (p0.y) min r31.w, r31.w, r24.y\n', 1)
    body = body.removesuffix(tail) + tail.removeprefix('    endif\n')
    assert not re.search(r'^ +setp_', text[end:], re.M)
    return text[:begin] + body + text[end:]


def keep_car_accumulator(text):
    """Leave the car result in place while independent proxies use r31.W.

    This removes only the car-result copy. The proxy's initial one, every MIN
    order/operand, inactive-proxy bypass and final car/proxy MIN remain exact.
    In particular no MIN reassociation across NaN factors is performed.
    """
    old='    mov r31.w, r17.w\n'
    assert text.count(old)==1
    text=text.replace(old,'',1)
    start=text.index('    mov r29, c180\n')
    end=text.index('    label l3\n',start)
    body=text[start:end]
    for old,new in (
        ('                  mov r17.w, c138.y\n','                  mov r31.w, c138.y\n'),
        ('                  min r31.w, r31.w, r17.w\n','                  min r17.w, r17.w, r31.w\n'),
        ('    mul oC0.xyz, r28, r31.w\n','    mul oC0.xyz, r28, r17.w\n')):
        assert body.count(old)==1
        body=body.replace(old,new,1)
    text=text[:start]+body+text[end:]
    start=text.index('    label l5\n')
    end=text.index('    label l2\n',start)
    body=text[start:end]
    assert body.count('min r17.w, r17.w, r24.y')==2
    assert len(re.findall(r'\br17\.w\b',body))==4
    body=body.replace('min r17.w, r17.w, r24.y','min r31.w, r31.w, r24.y')
    return text[:start]+body+text[end:]


def retain_native_one(text):
    """Retain fragment16's existing constant alpha before native projection.

    Alpha is always one and no native instruction writes r28.W afterwards.
    Its existing lane replaces two temporary MOV-one instructions. Car/proxy
    factor registers and every native arithmetic operation stay unchanged.
    """
    if '    if_ge c78.x, r6.z\n' not in text:return text,False
    old='    mov r28.w, c1.x\n'
    assert text.count(old)==1
    text=text.replace(old,'',1)
    start='    mul r0.xyz, c85.w, c85\n'
    assert text.count(start)==1
    text=text.replace(start,old+start,1)
    for move,operation,replacement in (
        ('      mov r6.x, c1.x\n','      mad r3.w, c83.x, -c83.x, r6.x\n',
         '      mad r3.w, c83.x, -c83.x, r28.w\n'),
        ('    mov r1.x, c1.x\n','    mad_sat r0.w, r0.w, -c82.x, r1.x\n',
         '    mad_sat r0.w, r0.w, -c82.x, r28.w\n')):
        assert text.count(move+operation)==1
        text=text.replace(move+operation,replacement,1)
    assert re.findall(r'^ +\w+ r28(?:\.([xyzw]+))?,',text,re.M)==['w','xyz']
    return text,True


def select_projection_scale(text):
    """Compute both original native scales and select the unchanged result.

    The only new math computes the old >=2 comparison as a signed difference.
    Spot arithmetic writes W scratch; point scratch X and depth W are killed
    before any later use. Both original texture coordinates and sample order
    remain. Computing both uniform light modes is not a performance claim.
    """
    marker='    if_ge c78.x, r6.z\n'
    if marker not in text:return text,False
    begin=text.index(marker)
    middle=text.index('    else\n',begin)
    end=text.index('    endif\n',middle)+len('    endif\n')
    spot=text[begin+len(marker):middle]
    point=text[middle+len('    else\n'):end-len('    endif\n')]
    assert spot.endswith('      mul r3.w, r3.w, r4.w\n')
    spot=spot.removesuffix('      mul r3.w, r3.w, r4.w\n')+'      mul r31.y, r3.w, r4.w\n'
    assert point=='''      dp3 r3.w, r4, r4
      rsq r3.w, r3.w
      rcp r4.x, r3.w
      mad r2.w, r2.w, -r3.w, c1.x
      mul r2.w, r4.x, r2.w
      rcp r3.w, r2.w
'''
    assert text[begin-len('    mov r6.z, c0.z\n'):begin]=='    mov r6.z, c0.z\n'
    assert not re.search(r'^ +\w+ r31(?:\.([xyzw]*y[xyzw]*))?,',text[:begin],re.M)
    new=spot+point+'''    add r6.z, c78.x, -r6.z
    cmp r3.w, r6.z, r31.y, r3.w
'''
    return text[:begin]+new+text[end:],True


def predicate_inactive_factors(text):
    """Keep the car/ped admission comparisons as predicated factor stores.

    The same ordered comparisons suppress every inactive factor update. Their
    private scratch arithmetic can execute; there are no texture instructions
    or predicate-register writes in any of the callees. This is a static-slot
    reduction, not a GPU performance claim. Predicated arithmetic costs TWO
    slots, including Microsoft's required extra predication slot.
    """
    for label,next_label,comparison,factor in (
        ('l3','l5','c189.y, r18.w','mul r17.w, r17.w, r24.z'),
        ('l5','l9','c138.x, r18.w','min r17.w, r17.w, r24.y')):
        begin=text.index(f'    label {label}\n')
        end=text.index(f'    label {next_label}\n',begin)
        body=text[begin:end]
        old=f'    if_lt {comparison}\n'
        assert body.count(old)==1 and body.endswith('    endif\n    ret\n')
        assert body.count('    '+factor+'\n')==1
        body=body.replace(old,f'    setp_lt p0.x, {comparison}\n',1)
        body=body.replace('    '+factor+'\n','    (p0.x) '+factor+'\n',1)
        body=body.removesuffix('    endif\n    ret\n')+'    ret\n'
        text=text[:begin]+body+text[end:]
    # Every helper is below L9; none can change the retained predicate.
    assert not re.search(r'^ +setp_',text[text.index('    label l9\n'):],re.M)
    return text


def zero_add_angle_dots(text):
    """Use DP3 for native pixel-position dots whose added lane is exact zero.

    vPos XY are finite nonnegative raster pixel coordinates. The extra product
    uses a copy of that X or Y and the exact +0 literal, retaining the original
    final +0 add, including signed-zero results. No texture decode is changed.
    """
    matches=list(re.finditer(r'^ +dp2add r26\.([xy]), (vPos(?:\.[xyzw]{4})?), (c\d+)(?:\.([xyzw]{4}))?, (c\d+\.[xyzw])\n',text,re.M))
    if not matches:return text,False
    assert len(matches)==2
    for m in reversed(matches):
        dest,src,reg,swizzle,zero=m.groups()
        zreg,zlane=zero.split('.')
        assert zreg==reg
        literals=re.search(r'^    def '+reg+r', ([^\n]+)\n',text,re.M)[1].split(', ')
        assert float(literals['xyzw'.index(zlane)])==0 and not literals['xyzw'.index(zlane)].startswith('-')
        swizzle=swizzle or 'xyzw'
        source=src.replace('vPos','vPos_abs') if src!='vPos' else 'vPos_abs.xyxx'
        coefficient=reg+'.'+swizzle[:2]+zlane+zlane
        line=f'      dp3 r26.{dest}, {source}, {coefficient}\n'
        text=text[:m.start()]+line+text[m.end():]
    return text,True


def uniform_car_auxiliary(text):
    """Decode the unchanged car packet in production CPU code, into c155.zw.

    The first two lanes retain ped radius/self policy. Existing car constants,
    marker, shapes, register count and renderer resources remain unchanged.
    The numerical harness consumes the compiled production decode for each
    complete shader, and checks it against the original assembled operations.
    """
    old='''          mul r13.w, r12.y, c138.z
          frc r12.y, r13.w
          add r13.w, r13.w, -r12.y
          add r12.y, r12.y, r12.y
          mul r13.w, r13.w, c185.w
'''
    assert text.count(old)==1
    return text.replace(old,'''          mov r12.y, c155.z
          mov r13.w, c155.w
''',1)


def share_signed_rotation_basis(text):
    """Use the same signed cosine/sine basis in both native filters.

    The modern rotation already builds {cos,-sin,sin,cos}. The legacy four
    directions are its XY, ZW, -XY and -ZW pairs. Hoist that existing one-slot
    sign construction and remove the legacy copy and second sign construction.
    No coordinate, radius product, saturation, atlas transform or tap moves.
    """
    if '    if_eq -c221_abs.x, c221_abs.x\n' not in text:
        return text,False
    start=text.index('    if_eq -c221_abs.x, c221_abs.x\n')
    middle=text.index('    else\n',start)
    block=text[start:middle]
    move=re.search(r'^      mov (r\d+)\.xy, r22\n',block,re.M)
    assert move
    original=move[1]
    sign=re.search(r'^      mul (r\d+), '+original+r'.xyxy, (c\d+\.[xyzw]{4})\n',block,re.M)
    assert sign
    signed,constant=sign.groups()
    register,swizzle=constant.split('.')
    values=re.search(r'^    def '+register+r', ([^\n]+)\n',text,re.M)[1].split(', ')
    assert [float(values['xyzw'.index(l)]) for l in swizzle]==[-1,1,1,-1]
    # Consume the original cos/sin source before the old sign instruction,
    # including the negated direction immediately preceding it.
    before=block[:sign.start()]
    after=block[sign.end():]
    before=before.replace(move[0],'')
    before=re.sub(r'(?<![\w])(-?)'+original+r'\.([xyzw]{4})(?=, r20.y)',
                  lambda m:m[1]+'r22.'+''.join({'x':'x','y':'z','z':'w','w':'w'}[c] for c in m[2]),before)
    # Two later consumers use the two opposite signed pairs. Choose swizzles
    # for the actual destination mask, never infer them from register names.
    lines=after.splitlines(keepends=True)
    consumers=0
    for n,line in enumerate(lines):
        match=re.fullmatch(r'      (mul|mad_sat) (r\d+\.(?:xy|zw)), '+signed+r'(?:\.xyxy|\.zwzw)?, (r20.y[^\n]*)\n',line)
        if not match:continue
        op,dest,rest=match.groups()
        src='-r22.xyxy' if op=='mul' else 'r22.xyxy'
        lines[n]=f'      {op} {dest}, {src}, {rest}\n'
        consumers+=1
    assert consumers==2,(original,signed,consumers)
    after=''.join(lines)
    if signed!=original:
        after=re.sub(r'(mul r\d+\.[xyzw]+, )(-?)'+original+r'\.([xyzw]{4})(, r20.y)',
                     lambda m:m[1]+m[2]+'r22.'+''.join({'x':'x','y':'z','z':'w','w':'w'}[c] for c in m[3])+m[4],after)
    rotation='      mul r22, r22.xyyx, c110.yzyy\n'
    assert text.count(rotation)==1 and rotation not in block
    text=text[:start]+before+after+text[middle:]
    text=text.replace(rotation,'',1)
    return text[:start]+rotation+text[start:],True


def retain_input_reciprocal(text):
    """Retain the original main reciprocal across all native and proxy work.

    Redirect only its destination and immediate consumer. The original result
    register still receives its following MUL exactly as before. No callee or
    native instruction may overwrite the retained lane.
    """
    writes = re.findall(r'^ +\w+ r31(?:\.([xyzw]+))?,',text,re.M)
    assert all(mask is not None and 'z' not in mask for mask in writes)
    head,tail = text.split('    label l12\n')
    match = re.search(r'^    rcp (r\d+\.[xyzw]), v0.w\n',head,re.M)
    assert match
    dest = match[1]
    line = f'    rcp {dest}, v0.w\n'
    following = head[match.end():].splitlines()[0]
    assert following.startswith(f'    mul {dest}, {dest}, ')
    head = head.replace(line,'    rcp r31.z, v0.w\n',1)
    head = head.replace(following,following.replace(f', {dest}, ', ', r31.z, '),1)
    old = '          rcp r14.y, v0.w\n          mul r14.y, r14.y, r14.x\n'
    assert tail.count(old)==1
    tail = tail.replace(old,'          mul r14.y, r31.z, r14.x\n',1)
    return head+'    label l12\n'+tail


def share_box_radius(text):
    """Subtract each caller's original inflation in the common box SDF leaf.

    Cars retain r12.y from the original main decode. Rounded boxes compute
    their own radius directly in that now-dead car lane. Pedestrians and the
    capsule branch do not consume that lane; no extra upload or resource exists.
    """
    start = text.index('      else\n',text.index('    label l9\n'))
    end = text.index('      endif\n',start)
    box = text[start:end]
    assert box.count('    add r20.w, r20.w, -r22.w\n')==2
    box = box.replace('    add r20.w, r20.w, -r22.w\n','')
    box = box.replace('r22.w','r12.y')
    text = text[:start]+box+text[end:]
    old = '    call l8\n    add r20.w, r20.w, -r12.y\n'
    assert text.count(old)==1
    text = text.replace(old,'    call l8\n',1)
    start = text.index('    label l8\n')
    end = text.index('    label l10\n',start)
    leaf = text[start:end]
    assert not re.search(r'^ +\w+ r12(?:\.[xyzw]+)?,',leaf,re.M)
    assert leaf.endswith('    ret\n')
    leaf = leaf.removesuffix('    ret\n')+'    add r20.w, r20.w, -r12.y\n    ret\n'
    return text[:start]+leaf+text[end:]


def bound_marker_packet(text):
    """Treat the marker's XY exact values as zero-width count intervals.

    Four bounded copies subtract the ORIGINAL four components, so even a
    MIN/MAX implementation returning a numeric bound for NaN cannot admit it.
    The absolute differences are nonnegative: their DP4 with ones is zero
    exactly when both marker fields match and both counts are in range.
    """
    old = '''    add r26.xy, r29, -c181
    add r26.x, r26_abs.x, r26_abs.y
      max r27.xy, r29.zwzw, c138.x
      min r27.xy, r27, c181.zwzw
      add r27.xy, r27, -r29.zwzw
      add r27.x, r27_abs.x, r27_abs.y
      add r26.x, r26.x, r27.x
'''
    new = '''    max r26, r29, c184
    min r26, r26, c181
    add r26, r26, -r29
    dp4 r26.x, r26_abs, c138.y
'''
    assert text.count(old)==1 and not re.search(r'\bc184\b',text)
    text = text.replace(old,new,1)
    return text.replace('    ps_3_0\n',
                        '    ps_3_0\n    def c184, 278, -278, 0, 0\n',1)


def share_yaw_extents(text):
    """Copy the identical Y/Z extents in the existing common yaw callee.

    Both callers consume the complete yaw input before any replacement of r19.
    Their subsequent writes to r23 touch X/W only until these extents are used.
    """
    line = '    mov r23.yz, r19.xzww\n'
    assert text.count(line) == 2
    text = text.replace(line, '')
    begin = text.index('    label l10\n')
    end = text.index('    label l11\n', begin)
    body = text[begin:end]
    assert body.endswith('    ret\n') and not re.search(r'\br23\b',body)
    body = body.removesuffix('    ret\n') + line + '    ret\n'
    return text[:begin]+body+text[end:]


def share_pair_lengths(text):
    """Share two clamped lengths without changing either shape's geometry.

    The pedestrian self square is independent of the shadow square/smoothing:
    compute it first, retaining both in r25.zw. Bounds and their independent
    closest/self clamps are already consumed. Its height register is then dead
    and can carry the existing common pedestrian radius. Capsule radius is
    already in that register. The two shapes retain their separate self offsets
    and ground decisions after the common leaf returns the second length.
    """
    begin = text.index('    label l5\n')
    end = text.index('    label l9\n', begin)
    ped = text[begin:end]
    old = '''    dp3 r20.w, r20, r20
    max r20.w, r20.w, c140.y
    rsq r20.w, r20.w
    rcp r20.w, r20.w
    add r20.w, r20.w, -c155.x
    call l4
    add r20.xyz, r15, -r23.xyww
    dp3 r20.w, r20, r20
    max r20.w, r20.w, c140.y
    rsq r20.w, r20.w
    rcp r20.w, r20.w
'''
    new = '''    dp3 r25.z, r20, r20
    add r20.xyz, r15, -r23.xyww
    dp3 r25.w, r20, r20
    mov r18.w, c155.x
    call l14
'''
    assert ped.count(old)==1
    ped = ped.replace(old,new,1)
    text = text[:begin]+ped+text[end:]
    old = '''    max r25.zw, r25, c140.y
    rsq r20.w, r25.z
    rcp r20.w, r20.w
    add r20.w, r20.w, -r18.w
    call l4
    rsq r20.w, r25.w
    rcp r20.w, r20.w
'''
    assert text.count(old)==1 and 'label l14' not in text
    text = text.replace(old,'    call l14\n',1)
    # Both consumers precede L14, and L4 follows L14: PS3 forward calls only.
    point = text.index('    label l4\n')
    leaf = '    label l14\n'+old+'    ret\n'
    return text[:point]+leaf+text[point:]


def converge_shape_self_tail(text):
    """Join the two shape branches after their distinct self/ground math.

    Keep both SDFs and both radius subtractions. The capsule's self square
    root writes the otherwise dead r20.w, so neither branch needs a copy.
    The common comparisons retain their original order and NaN choices.
    """
    capsule = '''    max r25.w, r25.w, c140.y
    rsq r25.w, r25.w
    rcp r25.w, r25.w
    add r25.w, r25.w, -r18.w
    add r25.w, r25.w, -c139.y
    min r25.x, r18.z, r19.z
    add r25.x, r25.x, c140.z
    add r25.x, r15.z, -r25.x
    cmp r25.w, r25.x, r25.w, c138.y
    cmp r24.y, r25.w, r24.y, c138.y
    min r17.w, r17.w, r24.y
'''
    tail = '''    add r20.w, r20.w, -c139.y
    add r25.x, r25.x, c140.z
    add r25.x, r15.z, -r25.x
    cmp r20.w, r25.x, r20.w, c138.y
    cmp r24.y, r20.w, r24.y, c138.y
    min r17.w, r17.w, r24.y
'''
    box = '''    add r20.w, r20.w, -c139.y
    add r25.x, r18.z, -r19.w
    add r25.x, r25.x, c140.z
    add r25.x, r15.z, -r25.x
    cmp r20.w, r25.x, r20.w, c138.y
    cmp r24.y, r20.w, r24.y, c138.y
    min r17.w, r17.w, r24.y
      endif
'''
    assert text.count(capsule)==1 and text.count(box)==1
    new_capsule = '''    max r20.w, r25.w, c140.y
    rsq r20.w, r20.w
    rcp r20.w, r20.w
    add r20.w, r20.w, -r18.w
    min r25.x, r18.z, r19.z
'''
    return text.replace(capsule,new_capsule,1).replace(
        box,'    add r25.x, r18.z, -r19.w\n      endif\n'+tail,1)


def pack_capsule_clamps(text):
    """Clamp the two independent squared lengths in one vector operation."""
    start=text.index('    label l9\n')
    end=text.index('      else\n',start)
    body=text[start:end]
    first='''    dp3 r20.w, r21, r21
    max r20.w, r20.w, c140.y
    rsq r20.w, r20.w
'''
    second='    max r20.w, r25.w, c140.y\n'
    assert body.count(first)==1 and body.count(second)==1
    # The earlier self-square is retained in W. Its XYZ source is dead after
    # its DP3, and the smoothing leaf writes only r24.y/w.
    body=body.replace(first,'''    dp3 r25.z, r21, r21
    max r25.zw, r25, c140.y
    rsq r20.w, r25.z
''',1).replace(second,'',1)
    # RCP still reads the preceding RSQ destination, exactly as before.
    body=body.replace('    rsq r20.w, r20.w\n    rcp r20.w, r20.w\n    add r20.w, r20.w, -r18.w\n    min r25.x',
                      '    rsq r20.w, r25.w\n    rcp r20.w, r20.w\n    add r20.w, r20.w, -r18.w\n    min r25.x',1)
    return text[:start]+body+text[end:]


def pack_car_fade(text):
    """Pack independent width and fade products; retain the copied fade."""
    old='''    mul r17.y, r18.w, c189.x
    frc r17.z, r17.y
    mul r23.x, r17.z, c189.y
    add r17.y, r17.y, -r17.z
    mul r17.y, r17.y, c189.z
'''
    new='''    mul r23.w, r18.w, c189.x
    frc r23.x, r23.w
    add r23.w, r23.w, -r23.x
    mul r23.xw, r23.xxxw, c189.yyyz
'''
    assert text.count(old)==1
    text=text.replace(old,new,1)
    begin=text.index('    label l3\n');end=text.index('    label l5\n',begin)
    body=text[begin:end]
    assert body.count('    mad r24.z, r24.z, r17.y, c138.y\n')==1
    body=body.replace('    mad r24.z, r24.z, r17.y, c138.y\n',
                      '    mad r24.z, r24.z, r23.w, c138.y\n',1)
    for label in ('l11','l2','l8','l4'):
        match=re.search(r'^    label '+label+r'\n(.*?)(?=^    label |\Z)',text,re.M|re.S)
        assert match
        assert not re.search(r'^ +\w+ r23(?:\.[xyzw]*w[xyzw]*)?,',match[1],re.M)
    return text[:begin]+body+text[end:]


def retain_car_dimensions(text):
    """Keep the original rounded inflated dimensions in the dead yaw input.

    L10 consumes the complete yaw input first. Every later callee leaves r19
    untouched. The original vector ADD result can serve the squared projection,
    taper denominators, second sample and self-plane calculation without three
    separate scalar ADDs or a copy. No arithmetic is reassociated.
    """
    begin=text.index('    label l3\n');end=text.index('    label l5\n',begin)
    body=text[begin:end]
    old='    add r24.xyz, r23, r12.y\n    mul r24.xyz, r24, r24\n'
    assert body.count(old)==1
    body=body.replace(old,'    add r19.xyz, r23, r12.y\n    mul r24.xyz, r19, r19\n',1)
    old='    add r24.y, r23.z, r12.y\n    mul r24.y, r24.y, c186.w\n'
    assert body.count(old)==1
    body=body.replace(old,'    mul r24.y, r19.z, c186.w\n',1)
    old='    add r25.x, r23.z, r12.y\n    add r25.x, r21.z, r25.x\n'
    assert body.count(old)==1
    body=body.replace(old,'    add r25.x, r21.z, r19.z\n',1)
    text=text[:begin]+body+text[end:]
    for label in ('l11','l2','l8','l4'):
        match=re.search(r'^    label '+label+r'\n(.*?)(?=^    label |\Z)',text,re.M|re.S)
        assert match and not re.search(r'^ +\w+ r19(?:\.[xyzw]+)?,',match[1],re.M)
    begin=text.index('    label l2\n');end=text.index('    label l8\n',begin)
    body=text[begin:end]
    for old,new in (
        ('    add r25.w, r23.z, r12.y\n    rcp r25.w, r25.w\n','    rcp r25.w, r19.z\n'),
        ('    add r25.z, r23.y, r12.y\n    rcp r25.z, r25.z\n','    rcp r25.z, r19.y\n')):
        assert body.count(old)==1
        body=body.replace(old,new,1)
    return text[:begin]+body+text[end:]


def pack_scenery_flags(text):
    """Pack the two native fade comparisons, retaining both LRP operations."""
    old='''    mov r30.w, c76.x
    add r30.x, c114.x, -r30.w
    add r30.y, r30.w, -c114.y
    cmp r30.z, r30.x, c114.z, c114.w
    cmp r30.y, r30.y, c114.z, c114.w
    mul r30.y, r30.y, r30.z
'''
    if old not in text:return text,False
    new='''    mov r30.w, c76.x
    add r30.xy, c114, -r30.w
    mul r30.xy, r30, c182
    cmp r30.zw, r30.xyxy, c114.z, c114.w
    mul r30.y, r30.z, r30.w
'''
    assert text.count(old)==1
    # Negating the reversed upper subtraction preserves its comparison,
    # including zero equality and unordered rejection. X still feeds LRP;
    # retaining both LRPs preserves their original NaN arithmetic.
    return text.replace(old,new,1),True


def transpose_prop_bank(text):
    """Select three ordered record banks with four one-hot DP4 iterations.

    r30 is dead after the native stage; no proxy/car callee reads or writes it.
    Production PackShapeBank rejects nonfinite values before upload. The
    differential harness converts the same records with that compiled packer.
    """
    start = text.index('                  mov r18, c156\n')
    end = text.index('                  min r31.w, r31.w, r17.w\n',start)
    old = ''.join(f'                  mov r18, c{156+2*n}\n'
                  f'                  mov r19, c{157+2*n}\n'
                  '                  call l9\n' for n in range(12))
    assert text[start:end] == old
    assert not re.search(r'\br30\b',text[text.index('    label l3\n'):])
    assert not re.search(r'\bc183\b|\bi5\b',text)
    new = '                  mov r30, c183\n                  rep i5\n'
    for bank in range(3):
        for row in range(8):
            new += (f'                    dp4 r{18+row//4}.{"xyzw"[row%4]}, '
                    f'r30, c{156+bank*8+row}\n')
        new += '                    call l9\n'
    new += '                    mov r30, r30.wxyz\n                  endrep\n'
    return (text[:start]+new+text[end:]).replace('    ps_3_0\n',
        '    ps_3_0\n    def c183, 1, 0, 0, 0\n    defi i5, 4, 0, 0, 0\n',1)


def inline_shape_kernels(text):
    """Inline the two single-site analytic bodies into their shared dispatcher.

    The count gate and type comparison retain their ordering; both bodies and
    every math operation stay unchanged. Direct kernel checks extract these
    actual assembled branch bodies, instead of demanding redundant labels.
    """
    first = text.index('    label l6\n')
    second = text.index('    label l7\n',first)
    end = text.index('    label l2\n',second)
    capsule = text[first+len('    label l6\n'):second]
    box = text[second+len('    label l7\n'):end]
    assert capsule.endswith('    ret\n') and box.endswith('    ret\n')
    assert not re.search(r'\b(ret|label)\b',capsule[:-len('    ret\n')]+box[:-len('    ret\n')])
    old = '''      setp_lt p0.x, r19.w, c138.x
      callnz l6, p0.x
      callnz l7, !p0.x
'''
    assert text.count(old) == 1
    body = ('      if_lt r19.w, c138.x\n'+capsule.removesuffix('    ret\n')+
            '      else\n'+box.removesuffix('    ret\n')+'      endif\n')
    return (text[:first]+text[end:]).replace(old,body,1)


def clamp_count_guard(text):
    """Compare each count with its bounded copy, preserving NaN rejection.

    Subtract the original count after clamping: an unordered original remains
    NaN even if MIN/MAX returns a numeric operand. Infinity leaves a nonzero
    difference. Every finite valid count subtracts itself exactly.
    """
    old = '''      add r26.xy, c181.zwzw, -r29.zwzw
      cmp r26.xy, r26, c138.y, c138.x
      cmp r26.zw, r29.zwzw, c138.y, c138.x
      mul r26.xy, r26, r26.zwzw
      mul r26.x, r26.x, r26.y
      if_eq r26.x, c138.y
'''
    # Five original arithmetic instructions become four; the comparison flag
    # changes from one to zero, with the same accepted count interval.
    new = '''      max r26.xy, r29.zwzw, c138.x
      min r26.xy, r26, c181.zwzw
      add r26.xy, r26, -r29.zwzw
      add r26.x, r26_abs.x, r26_abs.y
      if_eq r26.x, c138.x
'''
    assert text.count(old) == 1
    return text.replace(old,new,1)


def transpose_native_offsets(text,receipt):
    """Four one-hot groups retain all sixteen native taps and their order.

    The static native offsets are transposed without numeric arithmetic. Each
    row retains its original decimal literals. A common single-tap leaf keeps
    the exact MUL/ADD, two coordinate MADs, TEXLDL and DP2ADD operations. The
    four-sample comparison and reduction still run once per ordered group.
    """
    if not receipt['native_filter_shared']:
        return text,receipt
    assert receipt['native_groups_shared']
    constants = []
    for n in range(8):
        match = re.search(r'^    def c'+str(130+n)+r', ([^\n]+)\n',text,re.M)
        assert match
        values = match[1].split(', ');assert len(values)==4
        constants.extend((values[:2],values[2:]))
    assert len(constants)==16
    for bank in range(4):
        for lane in range(2):
            row = ', '.join(constants[bank+4*column][lane] for column in range(4))
            text,count = re.subn(r'^    def c'+str(130+bank*2+lane)+r', [^\n]+\n',
                                f'    def c{130+bank*2+lane}, {row}\n',text,flags=re.M)
            assert count==1
    old = receipt['generated_filter']
    library = receipt['native_filter_library']
    coord = re.search(r'mad_sat r21, r23, r20.y, (r\d+\.xyxy)',library)[1]
    decode = re.search(r'dp2add r24.z, r26, (r\d+\.[xyzw]{4}), c110.w',library)[1]
    depth = re.search(r'mad r24, (r\d+\.[xyzw]), c66.w, r24',library)[1]
    final = old.splitlines()[-1]+'\n'
    new = '      mov r27, c183\n      rep i3\n'
    for bank in range(4):
        new += (f'        dp4 r12.x, r27, c{130+2*bank}\n'
                f'        dp4 r12.y, r27, c{131+2*bank}\n'
                '        call l13\n')
    new += f'''        mad r24, {depth}, c66.w, r24
        cmp r24, r24, c110.y, c110.w
        mov r25.xyz, r25.yzww
        dp4 r25.w, r24, -c110.x
        mov r27, r27.wxyz
      endrep
'''+final
    leaf = f'''    label l13
        mov r24.xyz, r24.yzww
        mul r21, r12.xyxy, r22
        add r23.xy, r21.xzxz, r21.ywyw
        mad_sat r21.xy, r23, r20.y, {coord}
        mad r21.xy, r21, c77.w, c77.xyxy
        texldl r26, r21.xyyy, s14
        dp2add r24.w, r26, {decode}, c110.w
    ret
'''
    assert text.count(old)==1 and text.count(library)==1
    # The native stage ends before the car/proxy users of r27.w. No native
    # callee consumes that selector except its one-hot decoding DP4s above.
    assert not re.search(r'\br27\b',library)
    text = text.replace(old,new,1).replace(library,leaf,1)
    receipt.update(generated_filter=new,native_filter_library=leaf,
                   native_offsets_transposed=True,native_taps=16,
                   native_group_reduction_retained=True)
    return text,receipt


def fold_main_guards(text):
    """Fold outer marker/count branches into each existing output gate.

    Every difference is absolute and nonnegative. Only all-zero differences
    select the original output condition; unordered/Inf inputs select zero.
    Constants can be loaded on rejection without invoking any analytic math.
    """
    first = text.index('    if_eq r26.x, c138.x\n',text.index('    mov r29, c150\n'))
    end = text.index('    mov r31.w, r17.w\n',first)
    car = text[first:end]
    assert car.startswith('    if_eq r26.x, c138.x\n') and car.endswith('    endif\n')
    car = car.removeprefix('    if_eq r26.x, c138.x\n').removesuffix('    endif\n')
    gate = '        if_lt c138.x, r13.x\n'
    assert car.count(gate)==1
    car = car.replace(gate,'        cmp r13.x, -r26_abs.x, r13.x, c138.x\n'+gate,1)
    text = text[:first]+car+text[end:]
    old = '''    if_eq r26.x, c138.x
      max r26.xy, r29.zwzw, c138.x
      min r26.xy, r26, c181.zwzw
      add r26.xy, r26, -r29.zwzw
      add r26.x, r26_abs.x, r26_abs.y
      if_eq r26.x, c138.x
                if_lt c138.x, r31.x
'''
    new = '''      max r27.xy, r29.zwzw, c138.x
      min r27.xy, r27, c181.zwzw
      add r27.xy, r27, -r29.zwzw
      add r27.x, r27_abs.x, r27_abs.y
      add r26.x, r26.x, r27.x
      cmp r26.x, -r26_abs.x, r31.x, c138.x
                if_lt c138.x, r26.x
'''
    assert text.count(old)==1
    text = text.replace(old,new,1)
    ending = '''                endif
      endif
    endif
    mul oC0.xyz'''
    assert text.count(ending)==1
    return text.replace(ending,'                endif\n    mul oC0.xyz',1)


def pack_ped_clamps(text):
    """Clamp closest and self Z independently in the two free SIMD lanes.

    r23.w retains the self clamp across the distance/smoothing operations.
    They write r20 and r24 only; the self subtraction can consume r23.xyww
    directly without copying the XY centre for a second time.
    """
    old = '''    max r23.z, r22.z, r25.x
    min r23.z, r23.z, r25.y
'''
    new = '''    mov r22.w, r15.z
    max r23.zw, r22.zwzw, r25.x
    min r23.zw, r23, r25.y
'''
    tail = '''    max r20.z, r15.z, r25.x
    min r20.z, r20.z, r25.y
    mov r20.xy, r18
    add r20.xyz, r15, -r20
'''
    assert text.count(old)==1 and text.count(tail)==1
    between = text[text.index(old)+len(old):text.index(tail)]
    writes = re.findall(r'^ +\w+ (r23(?:\.[xyzw]+)?),',between,re.M)
    assert writes==['r23.xy'], writes
    return text.replace(old,new,1).replace(tail,'    add r20.xyz, r15, -r23.xyww\n',1)


def trim_packed_yaw(text):
    """Keep the translated Z lane in its final register from the outset."""
    old = '''    add r20.xyz, r15, -r18
    mul r26.xy, r19.yxyx, c182.xyxy
    mul r21.xy, r20.x, r19
    mad r21.xy, r20.y, r26, r21
    mov r21.z, r20.z
'''
    new = '''    add r21.xyz, r15, -r18
    mul r26.xy, r19.yxyx, c182.xyxy
    mul r20.xy, r21.x, r19
    mad r21.xy, r21.y, r26, r20
'''
    assert text.count(old) == 1
    return text.replace(old,new,1)


def pack_ped_projection(text):
    """Pack independent numerator/denominator products in four SIMD lanes."""
    old = '''    mul r21.xy, r20, r16
    add r21.x, r21.x, r21.y
    mul r21.yz, r16.xxyw, r16.xxyw
    add r21.y, r21.y, r21.z
'''
    new = '''    mov r20.zw, r16.xyxy
    mul r21, r20, r16.xyxy
    add r21.xy, r21.xzxz, r21.ywyw
'''
    assert text.count(old) == 1
    return text.replace(old,new,1)


def share_car_smoothing(text):
    """Finish the two car samples inside their common tapered-SDF callee.

    Its third invocation is for the self-distance rejection. Computing an
    unused smooth factor there cannot affect r20.w or the retained r24.z first/
    second-sample minimum. Only r24.y/w are written by the smoothing leaf.
    """
    start = text.index('    label l3\n')
    end = text.index('    label l5\n',start)
    car = text[start:end]
    pair = '    call l2\n    call l4\n'
    assert car.count(pair) == 2 and car.count('call l2') == 3
    car = car.replace(pair,'    call l2\n')
    # The self-distance tail must never consume the extra factor's components.
    tail = car[car.rindex('    call l2\n')+len('    call l2\n'):]
    assert not re.search(r'\br24\.[xyw]\b',tail)
    text = text[:start]+car+text[end:]
    begin = text.index('    label l4\n')
    end = text.index('    label l2\n',begin)
    smooth = text[begin:end]
    writes = re.findall(r'^ +\w+ ([^,\n]+),',smooth,re.M)
    assert all(w in ('r24.y','r24.w') for w in writes), writes
    text = text[:begin]+text[end:]
    begin = text.index('    label l2\n')
    end = text.index('    label l8\n',begin)
    sdf = text[begin:end]
    assert sdf.endswith('    ret\n')
    sdf = sdf.removesuffix('    ret\n')+'    call l4\n    ret\n'
    return text[:begin]+sdf+text[end:]+smooth


def predicate_shape_type(text):
    """Keep the count gate, selecting exactly one shape kernel with p0.x.

    Neither kernel nor its leaves writes p0, so the inverse call retains the
    original ELSE decision, including unordered shape-type comparisons.
    """
    assert not re.search(r'\bp0\b',text)
    old = '''      if_lt r19.w, c138.x
        call l6
      else
        call l7
      endif
'''
    new = '''      setp_lt p0.x, r19.w, c138.x
      callnz l6, p0.x
      callnz l7, !p0.x
'''
    assert text.count(old) == 1
    return text.replace(old,new,1)


def fold_constant_self_policy(text):
    """The main shader sets r17.x=1 before every car/ped invocation.

    No callee writes that component, so these CMPs always select their first
    value, including when the distance is NaN. Audit the whole write set rather
    than inferring the invariant from the direct-entry test fixtures.
    """
    initialized = text[text.index('    mov r17.w, c138.y\n'):]
    writes = re.findall(r'^\s*\w+ r17(?:\.([xyzw]+))?,',initialized,re.M)
    assert [mask for mask in writes if mask is None or 'x' in mask] == ['x','xw']
    assert 'mov r17.x, c138.y' in text and 'mov r17.xw, c138.y' in text
    line = '    cmp r20.w, r17.x, r20.w, c138.y\n'
    assert text.count(line) == 2
    text = text.replace(line,'')
    text = re.sub(r'^ +mov r17.x, c138.y\n','',text,flags=re.M)
    return text.replace('mov r17.xw, c138.y','mov r17.w, c138.y',1)


def share_native_groups(text,receipt):
    """Load two offsets per group instead of shifting an eight-vector bank.

    All eight constants and sixteen taps remain in their original order. Four
    literal group calls replace the outer repeat; a two-iteration inner repeat
    needs one bank shift. This trades executed CALL overhead for fewer static
    slots and is not a performance claim.
    """
    if not receipt['native_filter_shared']:
        return text,receipt
    old = receipt['generated_filter']
    begin = old.index('        rep i4\n')
    finish = old.index('\n      endrep\n',begin)+1
    group = old[begin:finish]
    chain = ''.join(f'          mov r{12+n}, r{13+n}\n' for n in range(7))
    assert group.count(chain) == 1
    group = group.replace(chain,'          mov r12, r13\n',1)
    final = old.splitlines()[-1]+'\n'
    new = ''.join(f'      mov r12, c{130+2*n}\n'
                  f'      mov r13, c{131+2*n}\n'
                  '      call l13\n' for n in range(4))+final
    library = '    label l13\n'+group+'    ret\n'
    assert text.count(old) == 1 and 'label l13' not in text
    text = text.replace(old,new,1)+library
    receipt.update(generated_filter=new,native_filter_library=library,
                   native_groups_shared=True)
    return text,receipt


def share_output_guard(text):
    """Compute the identical output magnitude once before either backend.

    r31.x is independent of the saved car factor in r31.w and is never written
    by a callee. Preserve the car's subsequent policy comparisons separately.
    """
    old = '''    max r13.x, r28_abs.x, r28_abs.y
    max r13.x, r13.x, r28_abs.z
'''
    # Indentation differs in the two original nested blocks.
    pattern = r'(?m)^ +max r13.x, r28_abs.x, r28_abs.y\n +max r13.x, r13.x, r28_abs.z\n'
    assert len(re.findall(pattern,text)) == 2
    text = re.sub(pattern,'',text)
    text = text.replace('    mov r17.w, c138.y\n',
                        '    mov r17.w, c138.y\n'+old.replace('r13.x','r31.x'),1)
    assert text.count('cmp r13.x, -r13.x, c138.x, r12.w') == 1
    text = text.replace('cmp r13.x, -r13.x, c138.x, r12.w',
                        'cmp r13.x, -r31.x, c138.x, r12.w',1)
    assert text.count('if_lt c138.x, r13.x') == 2
    # The first IF follows the car-only CMPs; only the proxy IF uses magnitude.
    point = text.index('    mov r31.w, r17.w\n')
    return text[:point]+text[point:].replace('if_lt c138.x, r13.x',
                                            'if_lt c138.x, r31.x',1)


def pack_native_angles(text):
    """Share independent FRC lanes without changing either angle's order."""
    start = text.find('      dp2add r26.x, vPos, ')
    if start < 0:
        return text
    end = text.index('      cmp r26.x, -c221_abs.x, r26.x, r27.x\n',start)
    body = text[start:end]
    legacy, modern = body.split('      dp2add r27.x, ',1)
    assert len(legacy.splitlines()) == 4
    modern = '      dp2add r27.x, '+modern
    assert len(modern.splitlines()) == 5
    legacy_lines = legacy.splitlines(keepends=True)
    modern_lines = modern.splitlines(keepends=True)
    assert legacy_lines[2].strip() == 'frc r26.x, r26.x'
    assert modern_lines[1].strip() == 'frc r27.x, r27.x'
    # Use the spare Y lane in r26 rather than adding a packing MOV.
    modern_lines = [s.replace('r27.x','r26.y') for s in modern_lines]
    packed = ''.join(legacy_lines[:2])+modern_lines[0]
    packed += '      frc r26.xy, r26\n'
    packed += legacy_lines[3]+''.join(modern_lines[2:])
    return text[:start]+packed+text[end:].replace(
        'cmp r26.x, -c221_abs.x, r26.x, r27.x',
        'cmp r26.x, -c221_abs.x, r26.x, r26.y',1)


def finish_shared_projection(text):
    """Share the common projection finish, retaining the prop-only clamp.

    The selector copies either the original car denominator or the prop's
    clamped denominator. Both original product and MAD orders are retained.
    Labels remain separate RET-terminated subroutines as required by PS3.
    """
    tail = '''    rcp r24.y, r24.y
    mul_sat r24.x, -r24.x, r24.y
    mad r20.xyz, r22, r24.x, r21
'''
    car = '    call l11\n'+tail
    prop = '    call l11\n    max r24.y, r24.y, c140.y\n'+tail
    assert text.count(car) == 1 and text.count(prop) == 1
    text = text.replace(car,'    call l11\n',1).replace(prop,'    call l11\n',1)
    start = text.index('    label l11\n')
    end = text.index('    label l12\n',start)
    body = text[start:end]
    assert body.endswith('    ret\n')
    body = body.removesuffix('    ret\n')+'''    max r26.x, r24.y, c140.y
    cmp r24.y, r27.w, r26.x, r24.y
'''+tail+'    ret\n'
    return text[:start]+body+text[end:]


def compact_car_marker(text):
    old = '''    if_eq r29.x, c190.x
      if_eq r29.y, c190.y
'''
    new = '''    add r26.xy, r29, -c190
    add r26.x, r26_abs.x, r26_abs.y
    if_eq r26.x, c138.x
'''
    assert text.count(old) == 1
    text = text.replace(old,new,1)
    end = '''        endif
      endif
    endif
    mov r31.w, r17.w
'''
    assert text.count(end) == 1
    return text.replace(end,'''        endif
    endif
    mov r31.w, r17.w
''',1)


def pack_capsule_products(text):
    old = '''    mul r23.y, r22.y, r23.x
    mad r23.y, r22.w, -r22.z, r23.y
    mul r23.z, r22.x, r22.z
    mad r23.z, r22.y, -r22.y, r23.z
'''
    new = '''    mov r23.y, r22.z
    mul r23.yz, r22.xyxw, r23.xxyw
    mad r23.yz, r22.xwyw, -r22.xzyw, r23
'''
    assert text.count(old) == 1
    return text.replace(old,new,1)


def compact_guards(text):
    """Share guards while retaining rejection of NaN and out-of-range counts.

    CMP produces explicit zero/one validity flags. A failed comparison remains
    zero when multiplied by the other flags; arithmetic NaNs never enter that
    reduction. Constant loads for inactive cars are harmless register loads.
    """
    old = '''    if_eq r29.x, c181.x
      if_eq r29.y, c181.y
        if_ge r29.z, c138.x
          if_le r29.z, c181.z
            if_ge r29.w, c138.x
              if_le r29.w, c181.w
'''
    new = '''    add r26.xy, r29, -c181
    add r26.x, r26_abs.x, r26_abs.y
    if_eq r26.x, c138.x
      add r26.xy, c181.zwzw, -r29.zwzw
      cmp r26.xy, r26, c138.y, c138.x
      cmp r26.zw, r29.zwzw, c138.y, c138.x
      mul r26.xy, r26, r26.zwzw
      mul r26.x, r26.x, r26.y
      if_eq r26.x, c138.y
'''
    assert text.count(old) == 1
    text = text.replace(old, new, 1)
    end = '''                endif
              endif
            endif
          endif
        endif
      endif
    endif
    mul oC0.xyz'''
    assert text.count(end) == 1
    text = text.replace(end, '''                endif
      endif
    endif
    mul oC0.xyz''', 1)
    for a,b in ((143,144),(145,146),(147,148)):
        old = f'''          mov r18, c{a}
          if_lt c189.y, r18.w
            mov r19, c{b}
            call l3
          endif
'''
        assert text.count(old) == 1
        text = text.replace(old, f'''          mov r18, c{a}
          mov r19, c{b}
          call l3
''', 1)
    start = text.index('    label l3\n')
    end = text.index('    label l5\n', start)
    body = text[start:end]
    assert body.endswith('    ret\n')
    body = body.replace('    label l3\n','    label l3\n    if_lt c189.y, r18.w\n',1)
    body = body[:-len('    ret\n')]+'    endif\n    ret\n'
    return text[:start]+body+text[end:]


def share_box_distance(text):
    """Share the exact signed-box tail, retaining the two length policies.

    Vehicle fallback deliberately retains its existing unclamped zero-length
    calculation. Props retain their existing minimum squared-length clamp.
    The flag is internal, set to +/-1 at each complete production entry.
    """
    start = text.index('    label l8\n')
    end = text.index('    label l4\n', start)
    box = text[start:end]
    assert box.endswith('    ret\n')
    old = '    max r20.w, r20.w, c140.y\n'
    assert box.count(old) == 1
    box = box.replace(old, '''    max r26.x, r20.w, c140.y
    cmp r20.w, r27.w, r26.x, r20.w
''', 1)
    text = text[:start]+text[end:]
    old = '''    add r20.xyz, r20_abs, -r23
    max r20.w, r20.x, r20.y
    max r20.w, r20.w, r20.z
    min r20.w, r20.w, c138.x
    max r20.xyz, r20, c138.x
    dp3 r20.x, r20, r20
    rsq r20.x, r20.x
    rcp r20.x, r20.x
    add r20.w, r20.w, r20.x
'''
    assert text.count(old) == 1
    text = text.replace(old, '    call l8\n', 1)
    text = text.replace('    label l3\n','    label l3\n    mov r27.w, -c138.y\n',1)
    text = text.replace('    label l7\n','    label l7\n    mov r27.w, c138.y\n',1)
    # l2 now calls l8, so the shared body must follow that caller too.
    point = text.index('    label l10\n')
    text = text[:point]+box+text[point:]
    return text


def pack_yaw(text):
    """SIMD-pack independent XY operations without changing product/MAD order."""
    start = text.index('    label l10\n')
    end = text.index('    label l11\n',start)
    old = '''    label l10
    add r20.xyz, r15, -r18
    mul r21.x, r20.x, r19.x
    mad r21.x, r20.y, r19.y, r21.x
    mul r21.y, r20.x, r19.y
    mad r21.y, r20.y, -r19.x, r21.y
    mov r21.z, r20.z
    mul r22.x, r16.x, r19.x
    mad r22.x, r16.y, r19.y, r22.x
    mul r22.y, r16.x, r19.y
    mad r22.y, r16.y, -r19.x, r22.y
    mov r22.z, r16.z
    ret
'''
    assert text[start:end] == old
    new = '''    label l10
    add r20.xyz, r15, -r18
    mul r26.xy, r19.yxyx, c182.xyxy
    mul r21.xy, r20.x, r19
    mad r21.xy, r20.y, r26, r21
    mov r21.z, r20.z
    mul r22.xy, r16.x, r19
    mad r22.xy, r16.y, r26, r22
    mov r22.z, r16.z
    ret
'''
    text = text[:start]+new+text[end:]
    assert not re.search(r'\bc182\b',text[:start])
    return text.replace('    ps_3_0\n','    ps_3_0\n    def c182, 1, -1, 1, -1\n',1)


def share_native_rotation(text):
    """Compute both original angles, selecting before one common SINCOS.

    All angle operations and their order remain unchanged. Selecting the angle
    trades extra executed angle arithmetic for less static duplication. This
    is not a GPU timing claim. CMP(-abs(mode)) has the same zero/NaN/Inf branch
    choice as the original IF_EQ(-abs(mode), abs(mode)).
    """
    marker = '    if_eq -c221_abs.x, c221_abs.x\n'
    if marker not in text:
        return text, False
    start = text.index(marker)
    # Stop at the first SINCOS, not at later legacy sample/decode arithmetic.
    legacy_end = text.index('      sincos ',start)
    line_end = text.index('\n',legacy_end)+1
    original_legacy = text[start+len(marker):legacy_end]
    call = text[legacy_end:line_end]
    match = re.fullmatch(r'      sincos (r\d+)\.xy, (r\d+\.[xyzw])\n',call)
    assert match
    destination, angle = match.groups()
    assert len(original_legacy.splitlines()) == 4
    later = text.index('    else\n',line_end)+len('    else\n')
    noise_end = text.index('      sincos r22.xy, r21.x\n',later)
    original_noise = text[later:noise_end]
    assert len(original_noise.splitlines()) == 5
    legacy = original_legacy.replace(angle,'r26.x')
    noise = original_noise.replace('r21.x','r27.x')
    prefix = legacy+noise+'''      cmp r26.x, -c221_abs.x, r26.x, r27.x
      sincos r22.xy, r26.x
'''
    # Replace the later block first so earlier slice offsets remain valid.
    text = text[:later]+text[noise_end+len('      sincos r22.xy, r21.x\n'):]
    text = text[:start]+prefix+marker+f'      mov {destination}.xy, r22\n'+text[line_end:]
    return text, True


def share_projected_fetch(text):
    """Join identical native spotlight/point texture fetches after their IF."""
    match = re.search(r'^    if_ge c\d+\.x, r\d+\.z\n',text,flags=re.M)
    if not match:
        return text, False
    end = text.index('    endif\n',match.end())+len('    endif\n')
    block = text[match.start():end]
    pattern = re.compile(r'      mov (r\d+)\.zw, (c\d+\.[xyzw])\n'
                         r'      texldl (r\d+), \1, (s\d+)\n')
    fetches = list(pattern.finditer(block))
    assert len(fetches) == 2
    first, second = [m.groups() for m in fetches]
    assert first[1:] == second[1:] and first[0] == first[2]
    assert block.count(f'      mad {second[0]}.xy,') == 1
    block = block.replace(f'      mad {second[0]}.xy,',f'      mad {first[0]}.xy,',1)
    block = pattern.sub('',block)
    block += f'    mov {first[0]}.zw, {first[1]}\n'
    block += f'    texldl {first[2]}, {first[0]}, {first[3]}\n'
    return text[:match.start()]+block+text[end:], True


def share_projected_scale(text):
    """Converge native projection branches before their identical XY mapping.

    Only this exact register/liveness layout is rewritten: r1.xy is dead after
    the projected fetch until both components are written again by lighting.
    The point branch's final reciprocal writes the shared scale register;
    the spotlight branch calculates the same original scale in that register.
    """
    start = text.find('    if_ge c78.x, r6.z\n')
    if start < 0:
        return text, False
    end = text.index('    endif\n',start)+len('    endif\n')
    block = text[start:end]
    spot = '''      mul r6.xy, r1, r3.w
      mad r6.xy, r6, c1.y, c1.y
'''
    point = '''      rcp r2.w, r2.w
      mul r1.xy, r1, r2.w
      mad r6.xy, r1, c1.y, c1.y
'''
    assert block.count(spot) == 1 and block.count(point) == 1
    block = block.replace(spot,'',1).replace(point,'      rcp r3.w, r2.w\n',1)
    block += '    mul r6.xy, r1, r3.w\n    mad r6.xy, r6, c1.y, c1.y\n'
    # Do not infer liveness from a register's name. This exact short span
    # writes r1.x before any read and later writes r1.y independently.
    suffix = text[end:text.index('    mov r20.x, c77.z\n',end)]
    assert not re.search(r'\br1\b',suffix[:suffix.index('    mov r1.x, c1.x\n')])
    assert not re.search(r'\br1\.y\b',suffix)
    return text[:start]+block+text[end:], True
