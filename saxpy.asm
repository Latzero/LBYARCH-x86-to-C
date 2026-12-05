.code

saxpy_asm PROC
    ; Load 5th argument (z) into RAX before any stack adjustments
    mov rax, [rsp + 40]

    ; If n == 0, skip
    test rcx, rcx
    jz done

    ; Use R10 as element index i = 0
    xor r10, r10

main:
    cmp r10, rcx
    jae done

    ; Load scalar float X[i] into XMM0 (scalar SIMD)
    movss xmm0, dword ptr [r8 + r10 * 4]

    ; XMM0 = A * X[i]
    mulss xmm0, xmm1

    ; Load scalar float Y[i] into XMM2 and add: XMM0 = (A * X[i]) + Y[i]
    movss xmm2, dword ptr [r9 + r10 * 4]
    addss xmm0, xmm2

    ; Store scalar float result into Z[i]
    movss dword ptr [rax + r10 * 4], xmm0

    inc r10
    jmp main

done:
    ret
saxpy_asm ENDP

END