    ps_3_0
    def c217, 4, 0.125, 0, 0.25
    def c218, -0.25, -0.25, 0.75, 0.75
    def c184, 278, -278, 0, 0
    def c183, 1, 0, 0, 0
    defi i5, 4, 0, 0, 0
    def c182, 1, -1, 1, -1
    defi i3, 4, 0, 0, 0
    defi i4, 2, 0, 0, 0
    def c181, 278, -278, 4, 12
    def c139, 0.15, 0.1, 0, -0.1
    def c140, 0, 0.0001, 0.15, 0.25
    def c138, 0, 1, 0.5, 0.0500000007
    def c185, 3, -2, 31.875, 0.0500000007
    def c186, 8, -2.4000001, 1.5, -0.100000001
    def c189, 0.0625, 16, 0.0666666701, 0
    def c188, -0.600000024, -0.100000001, 0, 0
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
    def c130, 0.189936459, -0.509063423, 0.697801948, -0.751586139
    def c131, 0.0270871148, -0.0652868152, 0.277117342, -0.416098773
    def c132, -0.21261242, 0.507855177, -0.699096322, 0.910293758
    def c133, 0.23391293, -0.287597597, 0.321096063, -0.170145273
    def c134, 0.0477178134, -0.152306169, 0.356514245, -0.534347117
    def c135, -0.366684079, 0.6426121, -0.706641495, 0.805859327
    def c136, 0.297730982, -0.302401692, 0.266889989, -0.113327011
    def c137, 0.398259878, -0.580507278, 0.836019099, -0.949002564
    dcl_texcoord v0
    dcl vPos.xy
    dcl_texcoord9 v9
    dcl_2d s0
    dcl_2d s1
    dcl_2d s2
    dcl_2d s4
    dcl_2d s5
    dcl_2d s14
    mov r28.w, c1.x
    mul r0.xyz, c85.w, c85
    add r1.xy, c0.x, vPos
    mul r1.xy, r1, c86.zwzw
    texld r2, r1, s5
    texld r3, r1, s1
    pow r19.x, c209_abs.z, r2.x
    mul r2.y, r19.x, c209.w
    rcp r31.z, v0.w
    mul r0.w, r31.z, r2.y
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
      mad r3.w, c83.x, -c83.x, r28.w
      rsq r3.w, r3.w
      mul r3.w, r3.w, c83.x
      rcp r4.w, r2.w
      mul r31.y, r3.w, r4.w
    mul r6.xy, r1, r31.y
    mad r6.xy, r6, c1.y, c1.y
    mov r6.zw, c1.z
    texldl r6, r6, s0
    mad r4.xyz, v0, -r0.w, c1.w
    nrm r7.xyz, r4
    add r4.xyz, -r2, c79
    dp3 r0.w, r4, r4
    add r4.xyz, r4, c1.w
    nrm r8.xyz, r4
    mad_sat r0.w, r0.w, -c82.x, r28.w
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
    cmp r29.xyz, -r1.x, c1.xzzw, c1.zxzw
    mov r2.w, -r1_abs.x
    dp3 r1.y, r2.xyww, r2.xyww
    rsq r1.y, r1.y
    rcp r1.y, r1.y
    add r1.x, r1_abs.x, r1.y
    rcp r1.x, r1.x
    mul r2.xy, r2, r1.x
    mad r2.xy, r2, c3, c3.x
    mov r30.w, c217.x
    mul r30.xy, c77, r30.w
    frc r30.xy, r30
    mad r30.xy, -r30, c77.w, c77
    mov r30.z, c67.z
    mul r30.z, r30.z, c217.y
    add r18, r30.xyxy, c217.zzww
    mad r18, r30.z, c182.xxyy, r18
      dp3 r26.xz, vPos_abs.xyxx, c4.xyzz
      mad r26.x, r26.x, c3.z, c3.x
      dp3 r26.y, vPos_abs.xyyy, c118.xyww
      frc r26.xy, r26
      mad r26.x, r26.x, c5.x, c5.y
      mul r26.y, r26.y, c118.z
      frc r26.y, r26.y
      mul r26.y, r26.y, c111.z
      cmp r26.x, -c221_abs.x, r26.x, r26.y
      sincos r22.xy, r26.x
      mul r22, r22.xyyx, c110.yzyy
    if_eq -c221_abs.x, c221_abs.x
      mul r4, r22, r20.y
      mad_sat r9.zw, r22.xyxy, r20.y, r2.xyxy
      mad_sat r9.xy, -r4, c1.y, r2
      mad_sat r2, r4.zwzw, c218, r2.xyxy
      mad r4.zw, r9, c77.w, c77.xyxy
      mad r9.xy, r9, c77.w, c77
      mad r2, r2, c77.w, c77.xyxy
      mov r21, r4.zwzw
      call l15
      mov r21, r2.zwzw
      call l15
      mov r21, r9
      call l15
      mov r21, r2
      call l15
      mad r2, r1.y, c66.w, r24
      cmp r2, r2, c1.x, c1.z
      dp4 r1.x, r2, c3.w
    else
      mov r27, c183
      rep i3
        dp4 r12.x, r27, c130
        dp4 r12.y, r27, c131
        call l13
        dp4 r12.x, r27, c132
        dp4 r12.y, r27, c133
        call l13
        dp4 r12.x, r27, c134
        dp4 r12.y, r27, c135
        call l13
        dp4 r12.x, r27, c136
        dp4 r12.y, r27, c137
        call l13
        mad r24, r1.y, c66.w, r24
        cmp r24, r24, c110.y, c110.w
        mov r25.xyz, r25.yzww
        dp4 r25.w, r24, -c110.x
        mov r27, r27.wxyz
      endrep
      dp4 r1.x, r25, -c110.x
    endif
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
    mul r19.x, v9.w, c209.x
    log r19.x, r19.x
    mul r19.x, r19.x, c209.y
    rcp r19.y, v9.w
    mul r19.y, r19.y, v9.z
    cmp oDepth, -v9_abs.y, r19.y, r19.x
    mov r17.xw, c138.y
    max r31.x, r28_abs.x, r28_abs.y
    max r31.x, r31.x, r28_abs.z
    mov r29, c150
    add r26.xy, r29, -c190
    add r26.x, r26_abs.x, r26_abs.y
        mov r12, c149
        cmp r13.x, -r31.x, c138.x, r12.w
        cmp r13.x, -r29.w, r12.w, r13.x
        cmp r13.x, -r26_abs.x, r13.x, c138.x
        if_lt c138.x, r13.x
          call l12
          mul r16.xy, r16, r12.z
          mov r18, c143
          mov r19, c144
          call l3
          mov r18, c145
          mov r19, c146
          call l3
          mov r18, c147
          mov r19, c148
          call l3
          add r17.w, r17.w, -c138.y
          mad r17.w, r17.w, r12.w, c138.y
        endif
    mov r29, c180
    max r26, r29, c184
    min r26, r26, c181
    add r26, r26, -r29
    dp4 r26.x, r26_abs, c138.y
      cmp r26.x, -r26_abs.x, r31.x, c138.x
                if_lt c138.x, r26.x
          call l12
                  mov r12.x, c138.z
                  mov r31.w, c138.y
                  mov r18, c151
                  call l5
                  mov r18, c152
                  call l5
                  mov r18, c153
                  call l5
                  mov r18, c154
                  call l5
                  mov r13.x, c138.x
                  mov r30, c183
                  rep i5
                    dp4 r18.x, r30, c156
                    dp4 r18.y, r30, c157
                    dp4 r18.z, r30, c158
                    dp4 r18.w, r30, c159
                    dp4 r19.x, r30, c160
                    dp4 r19.y, r30, c161
                    dp4 r19.z, r30, c162
                    dp4 r19.w, r30, c163
                    call l9
                    dp4 r18.x, r30, c164
                    dp4 r18.y, r30, c165
                    dp4 r18.z, r30, c166
                    dp4 r18.w, r30, c167
                    dp4 r19.x, r30, c168
                    dp4 r19.y, r30, c169
                    dp4 r19.z, r30, c170
                    dp4 r19.w, r30, c171
                    call l9
                    dp4 r18.x, r30, c172
                    dp4 r18.y, r30, c173
                    dp4 r18.z, r30, c174
                    dp4 r18.w, r30, c175
                    dp4 r19.x, r30, c176
                    dp4 r19.y, r30, c177
                    dp4 r19.z, r30, c178
                    dp4 r19.w, r30, c179
                    call l9
                    mov r30, r30.wxyz
                  endrep
                  min r17.w, r17.w, r31.w
                endif
    mul oC0, r28, r17.wwwx
    ret
    label l3
    mov r27.w, -c138.y
    setp_lt p0.x, c189.y, r18.w
    call l10
    mul r23.w, r18.w, c189.x
    frc r23.x, r23.w
    add r23.w, r23.w, -r23.x
    mul r23.xw, r23.xxxw, c189.yyyz
    add r19.xyz, r23, r12.y
    mul r24.xyz, r19, r19
    call l11
    call l2
    mov r24.z, r24.y
    mul r24.y, r19.z, c186.w
    add r24.y, r24.y, -r21.z
    rcp r24.w, r22.z
    mul_sat r24.x, r24.y, r24.w
    mad r20.xyz, r22, r24.x, r21
    call l2
    min r24.z, r24.z, r24.y
    mov r20.xyz, r21
    call l2
    add r20.x, r21.z, r19.z
    add r20.xw, r20, c188.yxxx
    cmp r20.w, r20.x, r20.w, c138.y
    cmp r24.z, r20.w, r24.z, c138.y
    add r24.z, r24.z, -c138.y
    mad r24.z, r24.z, r23.w, c138.y
    (p0.x) mul r17.w, r17.w, r24.z
    ret
    label l5
    setp_lt p0.x, c138.x, r18.w
    add r20.xy, r15, -r18
    mov r20.zw, r16.xyxy
    mul r21, r20, r16.xyxy
    add r21.xy, r21.xzxz, r21.ywyw
    max r21.y, r21.y, c138.w
    rcp r21.y, r21.y
    mul_sat r24.x, -r21.x, r21.y
    mad r22.xyz, r16, r24.x, r15
    add r25.x, r18.z, c155.x
    add r25.y, r18.z, r18.w
    add r25.y, r25.y, -c155.x
    mov r22.w, r15.z
    max r23.zw, r22.zwzw, r25.x
    min r23.zw, r23, r25.y
    mov r23.xy, r18
    add r20.xyz, r22, -r23
    dp3 r25.z, r20, r20
    add r20.xyz, r15, -r23.xyww
    dp3 r25.w, r20, r20
    mov r18.w, c155.x
    call l14
    add r20.w, r20.w, c155.y
    cmp r24.y, r20.w, r24.y, c138.y
    (p0.x) min r31.w, r31.w, r24.y
    ret
    label l9
    if_lt r13.x, r29.w
      if_lt r19.w, c138.x
    add r20.xyz, r19, -r18
    add r21.xyz, r15, -r18
    dp3 r22.x, r16, r16
    dp3 r22.y, r16, r20
    dp3 r22.z, r20, r20
    max r22.z, r22.z, c140.y
    dp3 r22.w, r16, r21
    dp3 r23.x, r20, r21
    rcp r23.w, r22.z
    mul_sat r24.w, r23.x, r23.w
    mad r25.xyz, r20, r24.w, -r21
    dp3 r25.w, r25, r25
    mov r23.y, r22.z
    mul r23.yz, r22.xyxw, r23.xxyw
    mad r23.yz, r22.xwyw, -r22.xzyw, r23
    max r23.z, r23.z, c140.y
    rcp r23.z, r23.z
    mul_sat r24.x, r23.y, r23.z
    mad r23.y, r22.y, r24.x, r23.x
    mul_sat r23.y, r23.y, r23.w
    mad r23.z, r22.y, r23.y, -r22.w
    max r22.x, r22.x, c140.y
    rcp r22.x, r22.x
    mul_sat r24.x, r23.z, r22.x
    mad r21.xyz, r16, r24.x, r21
    mad r21.xyz, r20, -r23.y, r21
    dp3 r25.z, r21, r21
    call l14
    add r20.w, r20.w, -r18.w
    min r20.x, r18.z, r19.z
      else
    mov r27.w, c138.y
    call l10
    mov r23.x, r18.w
    min r12.y, r23.x, r23.y
    min r12.y, r12.y, r23.z
    mul r12.y, r12.y, c138.z
    min r12.y, r12.y, c140.w
    add r23.xyz, r23, -r12.y
    mul r24.xyz, r23, r23
    max r24.xyz, r24, c140.y
    call l11
    call l8
    call l4
    mov r20.xyz, r21
    call l8
    add r20.x, r18.z, -r19.w
      endif
    add r20.xw, r20, c139
    add r20.x, r15.z, -r20.x
    cmp r20.w, r20.x, r20.w, c138.y
    cmp r24.y, r20.w, r24.y, c138.y
    min r31.w, r31.w, r24.y
    endif
    add r13.x, r13.x, c138.y
    ret
    label l2
    rcp r25.w, r19.z
    mul r25.w, r20.z, r25.w
    mad_sat r25.w, r25.w, c187.z, c187.w
    mul r25.xy, r25.w, c187.xyyy
    add r25.xy, r25, c138.y
    rcp r25.x, r25.x
    rcp r25.y, r25.y
    mul r20.xy, r20, r25
    rcp r25.z, r19.y
    mul r25.z, r20.y, r25.z
    mul r25.z, r25.z, r25.z
    mad r20.x, r25.z, c155.w, r20_abs.x
    call l8
    call l4
    ret
    label l8
    add r25.xyz, r20_abs, -r23
    max r25.w, r25.x, r25.y
    max r25.w, r25.w, r25.z
    min r25.w, r25.w, c138.x
    max r25.xyz, r25, c138.x
    dp3 r20.w, r25, r25
    max r26.x, r20.w, c140.y
    cmp r20.w, r27.w, r26.x, r20.w
    rsq r20.w, r20.w
    rcp r20.w, r20.w
    add r20.w, r20.w, r25.w
    add r20.w, r20.w, -r12.y
    ret
    label l10
    add r21.xyz, r15, -r18
    mul r26.xy, r19.yxyx, c182.xyxy
    mul r20.xy, r21.x, r19
    mad r21.xy, r21.y, r26, r20
    mul r22.xy, r16.x, r19
    mad r22.xy, r16.y, r26, r22
    mov r22.z, r16.z
    mov r23.yz, r19.xzww
    ret
    label l11
    rcp r25.x, r24.x
    rcp r25.y, r24.y
    rcp r25.z, r24.z
    mul r24.xyz, r21, r22
    dp3 r24.x, r24, r25
    mul r20.xyz, r22, r22
    dp3 r24.y, r20, r25
    max r26.x, r24.y, c140.y
    cmp r24.y, r27.w, r26.x, r24.y
    rcp r24.y, r24.y
    mul_sat r24.x, -r24.x, r24.y
    mad r20.xyz, r22, r24.x, r21
    ret
    label l12
          add r13.xy, vPos, c138.z
          mul r13.xy, r13, c86.zwww
          mov r13.zw, c138.x
          texldl r14, r13, s5
          pow r19.x, c209_abs.z, r14.x
          mul r14.x, r19.x, c209.w
          mul r14.y, r31.z, r14.x
          mad r15.xyz, v0, -r14.y, c15
          add r16.xyz, c79, -r15
    ret
    label l13
        mul r21, r12.xyxy, r22
        add r23.xy, r21.xzxz, r21.ywyw
        mad_sat r21.xy, r23, r20.y, r2.xyxy
        mad r21.xy, r21, c77.w, c77.xyxy
        mov r21.zw, r21.y
        call l15
    ret
    label l14
    max r25.zw, r25, c140.y
    rsq r20.w, r25.z
    rcp r20.w, r20.w
    add r20.w, r20.w, -r18.w
    call l4
    rsq r20.w, r25.w
    rcp r20.w, r20.w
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
    label l15
        mov r24.xyz, r24.yzww
        max r21.xy, r21, r18
        min r21.xy, r21, r18.zwzw
        texldl r26.xy, r21, s14
        dp3 r24.w, r26, r29
    ret
