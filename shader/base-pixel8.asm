    ps_3_0
    def c138, 0, 1, 0.5, 0.0500000007
    def c185, 3, -2, 31.875, 0.0500000007
    def c186, 8, -2.4000001, 1.5, -0.100000001
    def c189, 0.0625, 16, 0.0666666701, 0
    def c188, -0.600000024, 0, 0, 0
    def c187, -0.449999988, -0.25, 0.909090936, 0.0909090936
    def c190, 216, -216, 0, 0
    def c219, 1.83951739e+025, 3.99382587e+024, 4.54357875e+030, 1.96181785e-044
    def c0, 0.50999999, 512, 0.25, 256
    def c1, 0.998046875, 7.984375, 63.875, -127.999992
    def c2, 255, -128, -0, -7.9000001
    def c3, -8, -0, -1, 0.100000001
    def c4, 9.99999975e-006, 1.11111116, 0, 0.125
    dcl_texcoord v0
    dcl vPos.xy
    dcl_texcoord9 v9
    dcl_2d s0
    dcl_2d s1
    dcl_2d s2
    dcl_2d s4
    dcl_2d s5
    add r0.xy, c0.x, vPos
    mul r0.xy, r0, c77.zwzw
    texld r1, r0, s1
    mul r2.xyz, r1.w, c1
    frc r2.xyz, r2
    mad r2.xy, r2.yzzw, -c4.w, r2
    mad r1.xyz, r1, c0.w, r2
    add r1.xyz, r1, c1.w
    nrm r2.xyz, r1
    texld r1, r0, s4
    pow r19.x, c209_abs.z, r1.x
    mul r1.y, r19.x, c209.w
    rcp r0.z, v0.w
    mul r0.z, r0.z, r1.y
    mad r1.xyz, v0, -r0.z, c4.x
    mad r3.xyz, v0, -r0.z, c15
    add r3.xyz, -r3, c66
    nrm r4.xyz, r1
    dp3 r0.z, r4, r2
    add r0.z, r0.z, r0.z
    mad r1.xyz, r2, -r0.z, r4
    add r4.xyz, r3, c4.x
    dp3 r0.z, r3, r3
    mov r3.z, c3.z
    mad_sat r0.z, r0.z, -c73.x, -r3.z
    mul r0.z, r0.z, r0.z
    mad r0.z, r0.z, r0.z, -c3.w
    nrm r3.xyz, r4
    dp3_sat r0.w, r3, r1
    texld r1, r0, s2
    mul r1.y, r1.y, r1.y
    add r1.x, r1.x, r1.x
    mul r1.y, r1.y, c0.y
    pow r2.w, r0.w, r1.y
    mul r0.w, r0.z, c4.y
    dp3 r1.y, r3, -c72
    dp3_sat r1.z, r3, r2
    add r1.y, r1.y, -c74.x
    mul_sat r1.y, r1.y, c75.x
    mul r0.w, r0.w, r1.y
    mul r2.xyz, c76.w, c76
    mul r2.xyz, r0.w, r2
    cmp r2.xyz, r0.z, r2, -c2.z
    mul r3.xyz, r2.w, r2
    mul r1.yzw, r1.z, r2.xxyz
    texld r2, r0, s0
    texld r0, r0, s5
    mul r0.yzw, r1, r2.xxyz
    mad r1.xyz, r1.x, r3, r0.yzww
    mad r0.y, r0.x, c2.x, c2.y
    cmp r0.y, r0.y, c2.y, c2.z
    mad r0.x, r0.x, c2.x, r0.y
    add r0.y, r0.x, c2.w
    cmp r0.y, r0.y, c3.x, c3.y
    add r0.x, r0.x, r0.y
    add r0.x, r0.x, c3.z
    add r0.x, -r0_abs.x, c3.w
    cmp r0.x, r0.x, -c3.z, -c3.y
    mov r1.w, -c3.z
    mul r28, r1, r0.x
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
          mul r13.xy, r13, c77.zwww
          mov r13.zw, c138.x
          texldl r14, r13, s4
          pow r19.x, c209_abs.z, r14.x
          mul r14.x, r19.x, c209.w
          rcp r14.y, v0.w
          mul r14.y, r14.y, r14.x
          mad r15.xyz, v0, -r14.y, c15
          add r16.xyz, c66, -r15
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

// approximately 237 instruction slots used (7 texture, 230 arithmetic)
