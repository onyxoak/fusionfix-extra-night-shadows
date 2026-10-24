    ps_3_0
    def c138, 0, 1, 0.5, 0.0500000007
    def c185, 3, -2, 31.875, 0.0500000007
    def c186, 8, -2.4000001, 1.5, -0.100000001
    def c189, 0.0625, 16, 0.0666666701, 0
    def c188, -0.600000024, 0, 0, 0
    def c187, -0.449999988, -0.25, 0.909090936, 0.0909090936
    def c190, 216, -216, 0, 0
    def c114, -198, -199, 1, 0
    def c219, 1.83951739e+025, 3.99382587e+024, 4.54357875e+030, 3.08285662e-044
    def c0, 0.50999999, 512, 2, -0.999989986
    def c1, 1, 0.5, 0, 9.99999975e-006
    def c2, -0.100000001, 1.11111116, 0.100000001, 0.75
    def c3, 0.5, -0.5, 0.159154937, 0.25
    def c4, 3, 4.27199984, 0, 0
    def c5, 6.28318548, -3.14159274, -1, 1
    def c8, 17.0666656, 1.33333325, 0, 0
    def c110, -0.25, 1, -1, 0
    def c111, 0.159154937, 0.5, 6.28318548, -3.14159274
    def c112, 3, 4.27199984, 0, 0
    def c113, 0.75, -0.5, 0.5, 0
    def c118, 0.0671105608, 0.00583714992, 52.9829178, 0
    def c130, 0.189936459, 0.0270871148, -0.21261242, 0.23391293
    def c131, 0.0477178134, -0.366684079, 0.297730982, 0.398259878
    def c132, -0.509063423, -0.0652868152, 0.507855177, -0.287597597
    def c133, -0.152306169, 0.6426121, -0.302401692, -0.580507278
    def c134, 0.697801948, 0.277117342, -0.699096322, 0.321096063
    def c135, 0.356514245, -0.706641495, 0.266889989, 0.836019099
    def c136, -0.751586139, -0.416098773, 0.910293758, -0.170145273
    def c137, -0.534347117, 0.805859327, -0.113327011, -0.949002564
    dcl_texcoord v0
    dcl vPos.xy
    dcl_texcoord9 v9
    dcl_2d s0
    dcl_2d s1
    dcl_2d s2
    dcl_2d s4
    dcl_2d s5
    dcl_2d s14
    mul r0.xyz, c85.w, c85
    add r1.xy, c0.x, vPos
    mul r1.xy, r1, c86.zwzw
    texld r2, r1, s5
    texld r3, r1, s1
    pow r19.x, c209_abs.z, r2.x
    mul r2.y, r19.x, c209.w
    rcp r0.w, v0.w
    mul r0.w, r0.w, r2.y
    mad r2.xyz, v0, -r0.w, c15
    texld r4, r1, s4
    add r1.z, r4.x, r4.x
    mul r1.w, r4.y, r4.y
    mul r1.w, r1.w, c0.y
    texld r4, r1, s2
    mad r4.xyz, r4, c0.z, c0.w
    nrm r5.xyz, r4
    add r4.xyz, r2, -c79
    mov r6.xyz, c80
    mul r7.xyz, -r6.zxyw, c81.yzxw
    mad r6.xyz, -r6.yzxw, c81.zxyw, -r7
    dp3 r1.x, r6, r4
    dp3 r1.y, c81, r4
    dp3 r2.w, -c80, r4
    mov r6.z, c0.z
    if_ge c78.x, r6.z
      mov r6.x, c1.x
      mad r3.w, c83.x, -c83.x, r6.x
      rsq r3.w, r3.w
      mul r3.w, r3.w, c83.x
      rcp r4.w, r2.w
      mul r3.w, r3.w, r4.w
      mul r6.xy, r1, r3.w
      mad r6.xy, r6, c1.y, c1.y
      mov r6.zw, c1.z
      texldl r6, r6, s0
    else
      dp3 r3.w, r4, r4
      rsq r3.w, r3.w
      rcp r4.x, r3.w
      mad r2.w, r2.w, -r3.w, c1.x
      mul r2.w, r4.x, r2.w
      rcp r2.w, r2.w
      mul r1.xy, r1, r2.w
      mad r4.xy, r1, c1.y, c1.y
      mov r4.zw, c1.z
      texldl r6, r4, s0
    endif
    mad r4.xyz, v0, -r0.w, c1.w
    nrm r7.xyz, r4
    add r4.xyz, -r2, c79
    dp3 r0.w, r4, r4
    add r4.xyz, r4, c1.w
    nrm r8.xyz, r4
    mov r1.x, c1.x
    mad_sat r0.w, r0.w, -c82.x, r1.x
    mul r0.w, r0.w, r0.w
    mad r0.w, r0.w, r0.w, c2.x
    mul r1.x, r0.w, c2.y
    mul r0.xyz, r0, r1.x
    dp3 r1.x, r8, -c80
    add r1.x, r1.x, -c83.x
    mul_sat r1.x, r1.x, c84.x
    mul r0.xyz, r0, r1.x
    mov r20.x, c77.z
    mul r20.xy, r20.x, c8.xyyy
    mad r2.xyz, r5, r20.x, r2
    mul r4.xyz, r2.y, c73
    mad r2.xyw, r2.x, c72.xyzz, r4.xyzz
    mad r2.xyz, r2.z, c74, r2.xyww
    add r2.xyz, r2, c75
    add r1.x, r2.z, c76.z
    cmp r4.xy, -r1.x, c1.xzzw, c1.zxzw
    mov r2.w, -r1_abs.x
    dp3 r1.y, r2.xyww, r2.xyww
    rsq r1.y, r1.y
    rcp r1.y, r1.y
    add r1.x, r1_abs.x, r1.y
    rcp r1.x, r1.x
    mul r2.xy, r2, r1.x
    mad r2.xy, r2, c3, c3.x
    if_eq -c221_abs.x, c221_abs.x
      dp2add r1.x, vPos, c4, c4.z
      mad r1.x, r1.x, c3.z, c3.x
      frc r1.x, r1.x
      mad r1.x, r1.x, c5.x, c5.y
      sincos r9.xy, r1.x
      mul r2.zw, r9.xyyx, r20.y
      mul r10, r9.xyxy, c5.zwwz
      mul r4.zw, -r9.xyyx, r20.y
      mul r9.xy, r10, r20.y
      mad_sat r9.zw, r10, r20.y, r2.xyxy
      mad_sat r2.zw, r2, c2.w, r2.xyxy
      mad_sat r9.xy, r9, c1.y, r2
      mad_sat r2.xy, r4.zwzw, c3.w, r2
      mad r4.zw, r9, c77.w, c77.xyxy
      mad r2.zw, r2, c77.w, c77.xyxy
      mad r9.xy, r9, c77.w, c77
      mad r2.xy, r2, c77.w, c77
      texldl r10, r4.zwzw, s14
      dp2add r10.x, r10, r4, c1.z
      texldl r11, r2.zwzw, s14
      dp2add r10.y, r11, r4, c1.z
      texldl r9, r9, s14
      dp2add r10.z, r9, r4, c1.z
      texldl r2, r2, s14
      dp2add r10.w, r2, r4, c1.z
      mad r2, r1.y, c66.w, r10
      cmp r2, r2, c1.x, c1.z
      dp4 r1.x, r2, c3.w
    else
      dp2add r21.x, vPos.xyyy, c118.xyyy, c118.w
      frc r21.x, r21.x
      mul r21.x, r21.x, c118.z
      frc r21.x, r21.x
      mul r21.x, r21.x, c111.z
      sincos r22.xy, r21.x
      mul r22, r22.xyyx, c110.yzyy
      mul r21, c130.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c130.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r24, r21.xyyy, s14
      dp2add r24.x, r24, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.y, r23, r4.xyyy, c110.w
      mul r21, c131.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c131.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r23, r21.xyyy, s14
      dp2add r24.z, r23, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.w, r23, r4.xyyy, c110.w
      mad r24, r1.y, c66.w, r24
      cmp r24, r24, c110.y, c110.w
      dp4 r25.x, r24, -c110.x
      mul r21, c132.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c132.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r24, r21.xyyy, s14
      dp2add r24.x, r24, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.y, r23, r4.xyyy, c110.w
      mul r21, c133.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c133.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r23, r21.xyyy, s14
      dp2add r24.z, r23, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.w, r23, r4.xyyy, c110.w
      mad r24, r1.y, c66.w, r24
      cmp r24, r24, c110.y, c110.w
      dp4 r25.y, r24, -c110.x
      mul r21, c134.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c134.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r24, r21.xyyy, s14
      dp2add r24.x, r24, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.y, r23, r4.xyyy, c110.w
      mul r21, c135.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c135.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r23, r21.xyyy, s14
      dp2add r24.z, r23, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.w, r23, r4.xyyy, c110.w
      mad r24, r1.y, c66.w, r24
      cmp r24, r24, c110.y, c110.w
      dp4 r25.z, r24, -c110.x
      mul r21, c136.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c136.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r24, r21.xyyy, s14
      dp2add r24.x, r24, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.y, r23, r4.xyyy, c110.w
      mul r21, c137.xyxy, r22
      add r23.xy, r21.xzxz, r21.ywyw
      mul r21, c137.zwzw, r22
      add r23.zw, r21.xzxz, r21.ywyw
      mad_sat r21, r23, r20.y, r2.xyxy
      mad r21, r21, c77.w, c77.xyxy
      texldl r23, r21.xyyy, s14
      dp2add r24.z, r23, r4.xyyy, c110.w
      texldl r23, r21.zwww, s14
      dp2add r24.w, r23, r4.xyyy, c110.w
      mad r24, r1.y, c66.w, r24
      cmp r24, r24, c110.y, c110.w
      dp4 r25.w, r24, -c110.x
      dp4 r1.x, r25, -c110.x
    endif
    mov r30.w, c76.x
    add r30.x, c114.x, -r30.w
    add r30.y, r30.w, -c114.y
    cmp r30.z, r30.x, c114.z, c114.w
    cmp r30.y, r30.y, c114.z, c114.w
    mul r30.y, r30.y, r30.z
    lrp r29.x, r30.y, r30.x, c114.z
    lrp r1.x, r29.x, r1.x, c114.z
    mul r0.xyz, r0, r1.x
    cmp r0.xyz, r0.w, r0, c1.z
    dp3 r0.w, r7, r5
    add r0.w, r0.w, r0.w
    mad r2.xyz, r5, -r0.w, r7
    dp3_sat r0.w, r8, r2
    pow r2.x, r0.w, r1.w
    dp3_sat r0.w, r8, r5
    mul r1.xyw, r0.xyzz, r2.x
    mul r0.xyz, r0, r0.w
    mul r2.xyz, r3, r6
    mul r1.xyz, r1.z, r1.xyww
    mad r28.xyz, r2, r0, r1
    mov r28.w, c1.x
    mul r19.x, v9.w, c209.x
    log r19.x, r19.x
    mul r19.x, r19.x, c209.y
    rcp r19.y, v9.w
    mul r19.y, r19.y, v9.z
    cmp oDepth, -v9_abs.y, r19.y, r19.x
    mov r17.w, c138.y
    mov r29, c150
    if_eq r29.x, c190.x
      if_eq r29.y, c190.y
        mov r12, c149
        max r13.x, r28_abs.x, r28_abs.y
        max r13.x, r13.x, r28_abs.z
        cmp r13.x, -r13.x, c138.x, r12.w
        cmp r13.x, -r29.w, r12.w, r13.x
        if_lt c138.x, r13.x
          add r13.xy, vPos, c138.z
          mul r13.xy, r13, c86.zwww
          mov r13.zw, c138.x
          texldl r14, r13, s5
          pow r19.x, c209_abs.z, r14.x
          mul r14.x, r19.x, c209.w
          rcp r14.y, v0.w
          mul r14.y, r14.y, r14.x
          mad r15.xyz, v0, -r14.y, c15
          add r16.xyz, c79, -r15
          mul r16.xy, r16, r12.z
          mul r13.w, r12.y, c138.z
          frc r12.y, r13.w
          add r13.w, r13.w, -r12.y
          add r12.y, r12.y, r12.y
          mul r13.w, r13.w, c185.w
          mov r17.x, c138.y
          mov r18, c143
          if_lt c189.y, r18.w
            mov r19, c144
            call l3
          endif
          mov r18, c145
          if_lt c189.y, r18.w
            mov r19, c146
            call l3
          endif
          mov r18, c147
          if_lt c189.y, r18.w
            mov r19, c148
            call l3
          endif
          add r17.w, r17.w, -c138.y
          mad r17.w, r17.w, r12.w, c138.y
        endif
      endif
    endif
    mul oC0.xyz, r28, r17.w
    mov oC0.w, r28.w
    ret
    label l3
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
    mul r17.y, r18.w, c189.x
    frc r17.z, r17.y
    mul r23.x, r17.z, c189.y
    add r17.y, r17.y, -r17.z
    mul r17.y, r17.y, c189.z
    mov r23.yz, r19.xzww
    add r24.xyz, r23, r12.y
    mul r24.xyz, r24, r24
    rcp r25.x, r24.x
    rcp r25.y, r24.y
    rcp r25.z, r24.z
    mul r24.xyz, r21, r22
    dp3 r24.x, r24, r25
    mul r20.xyz, r22, r22
    dp3 r24.y, r20, r25
    rcp r24.y, r24.y
    mul_sat r24.x, -r24.x, r24.y
    mad r20.xyz, r22, r24.x, r21
    call l2
    call l4
    mov r24.z, r24.y
    add r24.y, r23.z, r12.y
    mul r24.y, r24.y, c186.w
    add r24.y, r24.y, -r21.z
    rcp r24.w, r22.z
    mul_sat r24.x, r24.y, r24.w
    mad r20.xyz, r22, r24.x, r21
    call l2
    call l4
    min r24.z, r24.z, r24.y
    mov r20.xyz, r21
    call l2
    add r20.w, r20.w, c188.x
    cmp r20.w, r17.x, r20.w, c138.y
    add r25.x, r23.z, r12.y
    add r25.x, r21.z, r25.x
    add r25.x, r25.x, c186.w
    cmp r20.w, r25.x, r20.w, c138.y
    cmp r24.z, r20.w, r24.z, c138.y
    add r24.z, r24.z, -c138.y
    mad r24.z, r24.z, r17.y, c138.y
    mul r17.w, r17.w, r24.z
    ret
    label l4
    mul r24.y, r12.x, r24.x
    max r24.y, r24.y, c138.w
    rcp r24.y, r24.y
    mul r24.y, r20.w, r24.y
    mad_sat r24.y, r24.y, c138.z, c138.z
    mad r24.w, r24.y, c185.y, c185.x
    mul r24.y, r24.y, r24.y
    mul r24.y, r24.y, r24.w
    ret
    label l2
    add r25.w, r23.z, r12.y
    rcp r25.w, r25.w
    mul r25.w, r20.z, r25.w
    mad_sat r25.w, r25.w, c187.z, c187.w
    mul r25.xy, r25.w, c187.xyyy
    add r25.xy, r25, c138.y
    rcp r25.x, r25.x
    rcp r25.y, r25.y
    mul r20.xy, r20, r25
    add r25.z, r23.y, r12.y
    rcp r25.z, r25.z
    mul r25.z, r20.y, r25.z
    mul r25.z, r25.z, r25.z
    mad r20.x, r25.z, r13.w, r20_abs.x
    add r20.xyz, r20_abs, -r23
    max r20.w, r20.x, r20.y
    max r20.w, r20.w, r20.z
    min r20.w, r20.w, c138.x
    max r20.xyz, r20, c138.x
    dp3 r20.x, r20, r20
    rsq r20.x, r20.x
    rcp r20.x, r20.x
    add r20.w, r20.w, r20.x
    add r20.w, r20.w, -r12.y
    ret

// approximately 473 instruction slots used (50 texture, 423 arithmetic)
