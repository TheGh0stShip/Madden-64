# Nintendo SDK graphics microcode 1.21, gspF3DLX_Rej_fifo.
# Source reconstruction from the archived SDK object. See docs/assembly-provenance.md.
# Blocks occur in RDRAM storage order. Each .org sets the DMA execution address.
# Register syntax follows the N64 Decomp Kit RSP assembler.

# DMA block 0, storage +0x0000, 3968 bytes.
.org 0x04001080
resident_imem:
    j resident_imem_18d8
     addi $29, $0, 0x110
    jal resident_imem_1fd4
     add $20, $0, $22
    lh $2, 0xB8($1)
    jr $2
     srl $2, $25, 23
resident_imem_109c:
    mfc0 $2, $c4
    andi $2, $2, 0x80
    bne $2, $0, resident_imem_10c0
     lh $21, 0x26($0)
resident_imem_10ac:
    bne $28, $27, 0x4001064
     lw $25, 0x0($27)
    j resident_imem_10c8
     lh $31, 0x104($0)
resident_imem_10bc:
    lh $21, 0xB6($0)
resident_imem_10c0:
    j resident_imem_10f0
     ori $30, $0, 0x20
resident_imem_10c8:
    addi $28, $0, 0xA80
    add $21, $0, $31
    addi $20, $0, 0x940
    add $19, $0, $26
    addi $26, $26, 0x140
    jal resident_imem_1fd4
     addi $18, $0, 0x13F
    jr $21
     addi $27, $0, 0x940
resident_imem_10ec:
    add $21, $0, $31
resident_imem_10f0:
    lw $19, 0x0($30)
    lh $18, 0x4($30)
    jal resident_imem_1fd4
     lh $20, 0x6($30)
    jal resident_imem_1fc4
     nop
    jr $21
resident_imem_110c:
     srl $12, $19, 22
    andi $12, $12, 0x3C
    lw $12, 0x160($12)
    sll $19, $19, 8
    srl $19, $19, 8
    jr $31
     add $19, $19, $12
resident_imem_1128:
    lh $20, 0x4A($29)
resident_imem_112c:
    mfc0 $6, $c6
    lw $19, 0x18($29)
    add $21, $0, $31
    bne $6, $0, resident_imem_112c
     sub $18, $23, $20
    mtc0 $19, $c9
    lw $23, 0x44($29)
    blez $18, resident_imem_11b0
     add $6, $19, $18
    sub $6, $23, $6
    bgez $6, resident_imem_1178
resident_imem_1158:
     mfc0 $6, $c11
    andi $6, $6, 0x400
    bne $6, $0, resident_imem_1158
resident_imem_1164:
     mfc0 $23, $c10
    lw $19, 0x40($29)
    beq $23, $19, resident_imem_1164
     nop
    mtc0 $19, $c8
resident_imem_1178:
    mfc0 $23, $c10
    sub $6, $19, $23
    bgez $6, resident_imem_1194
     add $6, $19, $18
    sub $6, $6, $23
    bgez $6, resident_imem_1178
     nop
resident_imem_1194:
    add $23, $19, $18
    addi $18, $18, -0x1
    jal resident_imem_1fd8
     addi $17, $0, 0x1
    sw $23, 0x18($29)
    xori $20, $20, 0x160
    sh $20, 0x4A($29)
resident_imem_11b0:
    jr $21
     addi $23, $20, 0x0
    andi $2, $2, 0xFE
    lh $2, 0x76($2)
    jr $2
     lbu $1, -0x1($27)
    sb $24, -0x7($27)
    sb $24, -0x6($27)
    j resident_imem_1a78
     sb $24, -0x5($27)
    sbv $v31[6], 0x1C($29)
    lw $19, 0x24($29)
    lw $3, 0xFE0($0)
    addi $20, $0, 0x380
    sub $3, $3, $19
    bgez $3, resident_imem_109c
     addi $19, $19, -0x40
    jal resident_imem_1fd4
     addi $18, $0, 0x3F
    jal resident_imem_1fc4
     addi $3, $0, 0x400
    j resident_imem_175c
     sw $19, 0x24($29)
    lbu $1, -0x5($27)
    lhu $2, -0x7($27)
    lh $5, 0x30E($1)
    add $5, $5, $2
    j resident_imem_109c
     sw $24, 0x0($5)
    sw $25, 0x10($29)
    sw $24, 0x14($29)
    lh $2, 0x6($29)
    andi $2, $2, 0xFFFD
    andi $3, $25, 0x1
    sll $3, $3, 1
    or $2, $2, $3
    j resident_imem_109c
     sh $2, 0x6($29)
    j resident_imem_1254
     addi $7, $29, 0x8
    addi $7, $29, 0xC
resident_imem_1254:
    lw $3, 0x0($7)
    lbu $5, -0x5($27)
    lbu $6, -0x6($27)
    addi $2, $0, 0x1
    sllv $2, $2, $5
    addi $2, $2, -0x1
    sllv $2, $2, $6
    nor $2, $2, $0
    and $2, $2, $3
    or $3, $2, $24
    sw $3, 0x0($7)
    lw $25, 0x8($29)
    j resident_imem_1368
     lw $24, 0xC($29)
    sll $3, $25, 2
    add $3, $3, $25
    sll $25, $3, 1
    sll $3, $24, 2
    add $3, $3, $24
    sll $24, $3, 1
    andi $25, $25, 0xFFFF
    addi $2, $0, 0x7FFF
resident_imem_12ac:
    lhu $3, 0x440($25)
    bne $3, $2, resident_imem_109c
     nop
    bne $25, $24, resident_imem_12ac
     addi $25, $25, 0x14
    lb $2, 0x38($29)
    addi $2, $2, -0x4
    bltz $2, resident_imem_10bc
     addi $3, $2, 0x336
    lw $26, 0x0($3)
    sb $2, 0x38($29)
    j resident_imem_109c
     addi $28, $27, 0x0
    srl $25, $25, 10
    lw $25, 0x444($25)
    sub $25, $25, $24
    bgtz $25, resident_imem_109c
     lw $24, -0x4($29)
    j resident_imem_18a8
     lw $2, 0x4($29)
    or $2, $2, $24
    j resident_imem_109c
     sw $2, 0x4($29)
    lw $2, 0x4($29)
    nor $3, $24, $0
    and $2, $2, $3
    j resident_imem_109c
     sw $2, 0x4($29)
    lbu $2, -0x7($27)
    sll $3, $25, 2
    add $3, $3, $25
    sll $3, $3, 1
    xori $2, $2, 0x18
    add $3, $3, $2
    j resident_imem_109c
     sw $24, 0x440($3)
    j resident_imem_10ac
     sw $24, -0x4($29)
    j resident_imem_1368
     lw $25, -0x4($29)
    sra $2, $25, 24
    addi $2, $2, 0x3
    bltz $2, resident_imem_1368
     addi $2, $2, 0x18
    jal resident_imem_110c
     add $19, $24, $0
    add $24, $19, $0
resident_imem_1368:
    jal resident_imem_1fc4
     lw $21, 0x18($29)
    mtc0 $21, $c9
    sw $25, 0x0($23)
    sw $24, 0x4($23)
    jal resident_imem_1128
     addi $23, $23, 0x8
    jal resident_imem_1fc4
     lw $21, 0x18($29)
    mtc0 $21, $c9
    bgtz $2, resident_imem_109c
     nop
    j resident_imem_10ac
     andi $2, $2, 0x1FE
    lh $2, 0xC0($2)
    jal resident_imem_1fc4
     lbu $1, -0x7($27)
    jr $2
     andi $6, $1, 0xF
    lh $8, 0xBA($0)
    sh $8, 0x106($0)
    lbu $9, -0x6($27)
    sll $8, $1, 2
    addu $8, $1, $8
    sll $8, $8, 1
    addi $7, $8, 0x440
    srl $9, $9, 2
    ldv $v21[0], 0x0($22)
    ldv $v21[8], 0x10($22)
    ldv $v22[0], 0x20($22)
    ldv $v22[8], 0x30($22)
    jal resident_imem_1800
     llv $v23[0], 0x14($29)
    vmov $v23[e10], $v19[0]
    jal resident_imem_1828
     llv $v23[8], 0x14($29)
resident_imem_13f8:
    vmudn $v17, $v12, $v21[0h]
    addi $22, $22, 0x40
    vmadh $v17, $v8, $v21[0h]
    llv $v18[0], -0x38($22)
    vmadn $v17, $v13, $v21[1h]
    llv $v18[8], -0x28($22)
    vmadh $v17, $v9, $v21[1h]
    lw $15, -0x34($22)
    vmadh $v17, $v10, $v21[2h]
    lw $16, -0x24($22)
    vmadn $v17, $v14, $v21[2h]
    andi $13, $3, 0x2
    vmadn $v17, $v15, $v31[1]
    bne $13, $0, resident_imem_18cc
     vmadh $v16, $v11, $v31[1]
    bltz $13, resident_imem_147c
     sub $13, $0, $13
    vadd $v24, $v18, $v31[0]
    vmudn $v28, $v12, $v22[0h]
    addi $14, $16, 0x0
    vmadh $v28, $v8, $v22[0h]
    sw $15, 0x8($7)
    vmadn $v28, $v13, $v22[1h]
    llv $v18[0], -0x18($22)
    vmadh $v28, $v9, $v22[1h]
    llv $v18[8], -0x8($22)
    vmadn $v28, $v14, $v22[2h]
    lw $15, -0x14($22)
    vmadh $v28, $v10, $v22[2h]
    lw $16, -0x4($22)
    vmadn $v28, $v15, $v31[1]
    bne $13, $0, resident_imem_18cc
     vmadh $v25, $v11, $v31[1]
resident_imem_147c:
    vmudl $v5, $v17, $v23[2]
    addi $9, $9, -0x2
    vmadm $v4, $v16, $v23[2]
    addi $7, $7, 0x50
    vmadn $v5, $v31, $v31[0]
    vmudl $v26, $v28, $v23[2]
    vmadm $v2, $v25, $v23[2]
    vmadn $v26, $v31, $v31[0]
    vrcph $v6[e11], $v4[3]
    vrcpl $v7[e11], $v5[3]
    vrcph $v6[e11], $v4[7]
    vrcpl $v7[e15], $v5[7]
    vrcph $v6[e15], $v2[3]
    vrcpl $v7[e10], $v26[3]
    lsv $v29[0], 0x76($0)
    vrcph $v6[e10], $v2[7]
    lsv $v29[2], 0x76($0)
    vrcpl $v7[e14], $v26[7]
    lsv $v29[4], 0x32($0)
    vrcph $v6[e14], $v31[0]
    lsv $v29[8], 0x76($0)
    vmov $v4[e10], $v2[3]
    lsv $v29[10], 0x76($0)
    vmov $v5[e10], $v26[3]
    lsv $v29[12], 0x32($0)
    vmov $v4[e14], $v2[7]
    vmov $v5[e14], $v26[7]
    vmudn $v7, $v7, $v31[2]
    vmadh $v6, $v6, $v31[2]
    vmadn $v7, $v31, $v31[0]
    lqv $v3[0], 0x60($0)
    vxor $v20, $v31, $v31
    vmudm $v24, $v24, $v23
    vmudm $v18, $v18, $v23
    vmudl $v26, $v7, $v5
    vmadm $v26, $v6, $v5
    vmadn $v26, $v7, $v4
    slv $v24[0], -0x44($7)
    vmadh $v2, $v6, $v4
    vmudh $v19, $v29, $v16[3h]
    vmudh $v29, $v29, $v25[3h]
    vsubc $v26, $v20, $v26
    vsub $v2, $v3, $v2
    vch $v3, $v16, $v19
    vcl $v3, $v17, $v17[3h]
    vmudl $v3, $v7, $v26
    cfc2 $10, $vcc
    vmadm $v3, $v6, $v26
    vmadn $v7, $v7, $v2
    vmadh $v6, $v6, $v2
    vch $v3, $v25, $v29
    andi $8, $10, 0x703
    vcl $v3, $v28, $v28[3h]
    sltiu $8, $8, 0x1
    vmudl $v5, $v17, $v7[3h]
    sll $8, $8, 1
    vmadm $v5, $v16, $v7[3h]
    cfc2 $12, $vcc
    vmadn $v5, $v17, $v6[3h]
    llv $v19[0], 0xB0($8)
    vmadh $v4, $v16, $v6[3h]
    andi $8, $10, 0x7030
    vmudl $v26, $v28, $v7[2h]
    sltiu $8, $8, 0x1
    vmadm $v26, $v25, $v7[2h]
    sll $8, $8, 1
    vmadn $v26, $v28, $v6[2h]
    llv $v19[8], 0xB0($8)
    vmadh $v2, $v25, $v6[2h]
    andi $8, $12, 0x703
    vmudl $v5, $v5, $v23[2]
    sltiu $8, $8, 0x1
    vmadm $v4, $v4, $v23[2]
    sll $8, $8, 1
    vmadn $v5, $v31, $v31[0]
    llv $v19[4], 0xB0($8)
    vmudl $v26, $v26, $v23[2]
    andi $8, $12, 0x7030
    vmadm $v2, $v2, $v23[2]
    sltiu $8, $8, 0x1
    vmadn $v26, $v31, $v31[0]
    sll $8, $8, 1
    vmudh $v20, $v1, $v31[1]
    llv $v19[12], 0xB0($8)
    vmadn $v20, $v5, $v0
    andi $8, $3, 0x1
    vmadh $v27, $v4, $v0
    lqv $v3[0], 0x330($0)
    vmadn $v20, $v31, $v31[0]
    ssv $v7[6], -0x3E($7)
    vmudh $v28, $v1, $v31[1]
    ldv $v21[0], 0x0($22)
    vmadn $v28, $v26, $v0
    ldv $v21[8], 0x10($22)
    vmadh $v17, $v2, $v0
    ldv $v22[0], 0x20($22)
    vmadn $v28, $v31, $v31[0]
    ldv $v22[8], 0x30($22)
    vadd $v16, $v27, $v31[2]
    addi $10, $7, -0x14
    vge $v27, $v27, $v19[0h]
    ssv $v6[6], -0x40($7)
    vadd $v25, $v17, $v31[2]
    beq $8, $0, resident_imem_1670
     vge $v17, $v17, $v19[2h]
    vmudn $v5, $v5, $v3[0]
    vmadh $v4, $v4, $v3[0]
    vmudn $v26, $v26, $v3[0]
    vmadh $v2, $v2, $v3[0]
    vadd $v4, $v4, $v3[1]
    vadd $v2, $v2, $v3[1]
    vge $v4, $v4, $v31[0]
    vge $v2, $v2, $v31[0]
    vlt $v4, $v4, $v3[2]
    sw $14, -0x50($7)
    vlt $v2, $v2, $v3[2]
    sw $15, -0x4C($7)
    sbv $v4[5], -0x31($10)
    sbv $v4[13], -0x39($10)
    sbv $v2[5], -0x35($10)
    lw $14, -0x50($7)
    sw $16, -0x50($7)
    lw $15, -0x4C($7)
    sbv $v2[13], -0x39($10)
    lw $16, -0x50($7)
resident_imem_1670:
    vand $v16, $v16, $v30[5]
    vand $v25, $v25, $v30[5]
    sdv $v27[0], -0x50($7)
    ssv $v20[4], -0x4A($7)
    bltz $9, resident_imem_16ec
     ssv $v16[2], -0x4E($7)
    slv $v24[8], -0x30($7)
    sdv $v27[8], -0x28($10)
    ssv $v6[14], -0x2C($7)
    ssv $v7[14], -0x2A($7)
    ssv $v20[12], -0x36($7)
    ssv $v16[10], -0x3A($7)
    blez $9, resident_imem_16ec
     sw $14, -0x34($7)
    addi $9, $9, -0x2
    slv $v18[0], -0x1C($7)
    sdv $v17[0], -0x28($7)
    ssv $v6[4], -0x18($7)
    ssv $v7[4], -0x16($7)
    ssv $v28[4], -0x22($7)
    ssv $v25[2], -0x26($7)
    bltz $9, resident_imem_16ec
     sw $15, -0x20($7)
    slv $v18[8], -0x8($7)
    sdv $v17[8], 0x0($10)
    ssv $v6[12], -0x4($7)
    ssv $v7[12], -0x2($7)
    ssv $v28[12], -0xE($7)
    ssv $v25[10], -0x12($7)
    bgtz $9, resident_imem_13f8
     sw $16, -0xC($7)
resident_imem_16ec:
    lh $8, 0x106($0)
    jr $8
     andi $8, $1, 0x1
    sbv $v31[6], 0x1C($29)
    bne $8, $0, resident_imem_176c
     andi $7, $1, 0x2
    addi $20, $0, 0x380
    andi $8, $1, 0x4
    beq $8, $0, resident_imem_1738
     lqv $v26[0], 0x30($22)
    lw $19, 0x24($29)
    lw $8, 0x4C($29)
    addi $17, $0, 0x1
    addi $1, $19, 0x40
    beq $19, $8, resident_imem_1738
     addi $12, $0, 0x3F
    jal resident_imem_1fd8
     sw $1, 0x24($29)
    jal resident_imem_1fc4
resident_imem_1738:
     lqv $v28[0], 0x10($22)
    beq $7, $0, resident_imem_1778
     lqv $v27[0], 0x20($22)
    sqv $v26[0], 0x30($20)
    lqv $v29[0], 0x0($22)
    sqv $v28[0], 0x10($20)
resident_imem_1750:
    addi $3, $0, 0x400
    sqv $v27[0], 0x20($20)
    sqv $v29[0], 0x0($20)
resident_imem_175c:
    addi $1, $0, 0x380
    addi $2, $0, 0x3C0
    j resident_imem_179c
     lh $31, 0xBA($0)
resident_imem_176c:
    lqv $v26[0], 0x30($22)
    j resident_imem_1738
     addi $20, $0, 0x3C0
resident_imem_1778:
    addiu $3, $0, 0xF80
    addu $1, $0, $22
    jal resident_imem_179c
     addu $2, $0, $20
    sqv $v6[0], 0x30($20)
    sqv $v5[0], 0x10($20)
    lqv $v27[0], 0x0($3)
    j resident_imem_1750
     lqv $v29[0], -0x20($3)
resident_imem_179c:
    addi $19, $3, 0x10
resident_imem_17a0:
    vmudh $v5, $v31, $v31[0]
    addi $18, $1, 0x8
resident_imem_17a8:
    ldv $v3[0], 0x0($2)
    ldv $v4[0], 0x20($2)
    lqv $v1[0], 0x0($1)
    lqv $v2[0], 0x20($1)
    ldv $v3[8], 0x0($2)
    ldv $v4[8], 0x20($2)
    vmadl $v6, $v4, $v2[0h]
    addi $1, $1, 0x2
    vmadm $v6, $v3, $v2[0h]
    addi $2, $2, 0x8
    vmadn $v6, $v4, $v1[0h]
    vmadh $v5, $v3, $v1[0h]
    bne $1, $18, resident_imem_17a8
     vmadn $v6, $v31, $v31[0]
    addi $2, $2, -0x20
    addi $1, $1, 0x8
    sqv $v5[0], 0x0($3)
    sqv $v6[0], 0x20($3)
    bne $3, $19, resident_imem_17a0
     addi $3, $3, 0x10
    jr $31
     nop
resident_imem_1800:
    addi $8, $0, 0x320
    lqv $v3[0], 0x50($0)
    lsv $v19[0], 0x2($29)
    lh $3, 0x4($29)
    ldv $v0[0], 0x0($8)
    ldv $v1[0], 0x8($8)
    ldv $v0[8], 0x0($8)
    ldv $v1[8], 0x8($8)
    jr $31
     vmudh $v0, $v0, $v3
resident_imem_1828:
    addi $8, $0, 0x400
    ldv $v11[0], 0x18($8)
    ldv $v11[8], 0x18($8)
    ldv $v15[0], 0x38($8)
    ldv $v15[8], 0x38($8)
    ldv $v8[0], 0x0($8)
    ldv $v9[0], 0x8($8)
    ldv $v10[0], 0x10($8)
    ldv $v12[0], 0x20($8)
    ldv $v13[0], 0x28($8)
    ldv $v14[0], 0x30($8)
    ldv $v8[8], 0x0($8)
    ldv $v9[8], 0x8($8)
    ldv $v10[8], 0x10($8)
    ldv $v12[8], 0x20($8)
    ldv $v13[8], 0x28($8)
    jr $31
     ldv $v14[8], 0x30($8)
    lqv $v0[0], 0x0($22)
    lh $5, 0x270($1)
    j resident_imem_109c
     sqv $v0[0], 0x0($5)
    bgtz $1, resident_imem_18a8
     lb $2, 0x38($29)
    addi $4, $2, -0x44
    bgtz $4, resident_imem_109c
     addi $3, $2, 0x336
    addi $2, $2, 0x4
    add $26, $26, $27
    sub $26, $26, $28
    sw $26, 0x0($3)
    sb $2, 0x38($29)
resident_imem_18a8:
    jal resident_imem_110c
     add $19, $24, $0
    add $26, $19, $0
    j resident_imem_109c
     addi $28, $27, 0x0
    nop
    ori $30, $0, 0x10
    beq $0, $0, resident_imem_10f0
     lh $21, 0x100($0)
resident_imem_18cc:
    ori $30, $0, 0x18
    beq $0, $0, resident_imem_10f0
     lh $21, 0xA0($0)
resident_imem_18d8:
    ori $2, $0, 0x2800
    mtc0 $2, $c4
    lqv $v31[0], 0x30($0)
    lqv $v30[0], 0x40($0)
    lw $4, 0xFC4($0)
    andi $4, $4, 0x1
    bne $4, $0, resident_imem_19cc
     sw $0, 0xFC4($0)
    lw $23, 0x28($1)
    lw $3, 0x2C($1)
    sw $23, 0x40($29)
    sw $3, 0x44($29)
    mfc0 $4, $c11
    andi $4, $4, 0x1
    bne $4, $0, resident_imem_193c
     mfc0 $4, $c9
    sub $23, $23, $4
    bgtz $23, resident_imem_193c
     mfc0 $5, $c10
    beq $5, $0, resident_imem_193c
     nop
    beq $5, $4, resident_imem_193c
     nop
    j resident_imem_1958
     ori $3, $4, 0x0
resident_imem_193c:
    mfc0 $4, $c11
    andi $4, $4, 0x400
    bne $4, $0, resident_imem_193c
     addi $4, $0, 0x1
    mtc0 $4, $c11
    mtc0 $3, $c8
    mtc0 $3, $c9
resident_imem_1958:
    sw $3, 0x18($29)
    addi $23, $0, 0xC80
    lw $5, 0x10($1)
    lw $2, 0x8($0)
    lw $3, 0x10($0)
    lw $4, 0x18($0)
    lw $6, 0x20($0)
    add $2, $2, $5
    add $3, $3, $5
    add $4, $4, $5
    add $6, $6, $5
    sw $2, 0x8($0)
    sw $3, 0x10($0)
    sw $4, 0x18($0)
    sw $6, 0x20($0)
    jal resident_imem_10ec
     addi $30, $0, 0x8
    jal resident_imem_10c8
     lw $26, 0x30($1)
    lw $2, 0x20($1)
    lw $3, 0x24($1)
    sw $2, 0x20($29)
    sw $2, 0x24($29)
    add $2, $2, $3
    sw $2, 0x4C($29)
    lw $2, -0x8($0)
    sw $2, 0x108($0)
    j 0x04001058
     nop
resident_imem_19cc:
    jal resident_imem_10ec
     addi $30, $0, 0x8
    lw $23, 0xB90($0)
    lw $28, 0xB84($0)
    lw $27, 0xB88($0)
    j resident_imem_109c
     lw $26, 0xB8C($0)
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
resident_imem_1a78:
    llv $v29[0], 0x34($29)
    vnxor $v22, $v31, $v31
    lpv $v2[0], -0x8($27)
    vxor $v18, $v31, $v31
    lbu $1, -0x3($27)
    vxor $v20, $v31, $v31
    lbu $2, -0x2($27)
    vxor $v16, $v31, $v31
    sll $19, $1, 2
    vmudn $v22, $v22, $v29[1]
    addu $19, $1, $19
    vmadl $v2, $v2, $v29[0]
    sll $1, $19, 1
    addiu $1, $1, 0x440
    sll $19, $2, 2
    mfc2 $5, $v2[2]
    mfc2 $7, $v2[6]
    addu $19, $2, $19
    sll $2, $19, 1
    mfc2 $3, $v2[14]
    mfc2 $6, $v2[4]
    addiu $2, $2, 0x440
    vxor $v0, $v0, $v0
    llv $v1[0], 0x0($5)
    vmov $v1[e10], $v2[1]
    llv $v1[8], 0x0($1)
    vmov $v1[e14], $v2[5]
    llv $v3[0], 0x0($7)
    vmov $v3[e10], $v2[3]
    llv $v3[8], 0x0($3)
    vmov $v3[e14], $v2[7]
    llv $v2[0], 0x0($6)
    llv $v2[8], 0x0($2)
    vadd $v29, $v0, $v1[0h]
    lsv $v29[2], 0x0($6)
    vadd $v28, $v0, $v1[1h]
    lsv $v29[4], 0x0($7)
    vsub $v4, $v3, $v1
    lsv $v29[10], 0x0($2)
    vadd $v27, $v0, $v2[1h]
    lsv $v29[12], 0x0($3)
    vsub $v8, $v1, $v2
    lw $21, 0x4($29)
    vsub $v5, $v2, $v1
    addi $4, $1, 0x0
    vadd $v26, $v0, $v3[1h]
    addi $8, $5, 0x0
    vlt $v25, $v28, $v27
    andi $20, $21, 0x2000
    vsubc $v29, $v29, $v30[0]
    sll $20, $20, 18
    vmudh $v8, $v8, $v4[0h]
    cfc2 $19, $vco
    vmadh $v8, $v4, $v5[0h]
    ctc2 $0, $vco
    vmrg $v24, $v1, $v2
    nor $19, $19, $0
    vmrg $v27, $v27, $v28
    sltiu $13, $19, 0x1000
    vmrg $v2, $v2, $v1
    andi $12, $19, 0xF00
    vge $v26, $v25, $v26
    mfc2 $9, $v8[10]
    vmrg $v23, $v24, $v3
    mfc2 $10, $v8[2]
    vmrg $v1, $v3, $v24
    sltiu $12, $12, 0x100
    sltu $9, $20, $9
    vlt $v27, $v27, $v26
    sltu $10, $20, $10
    vmrg $v3, $v23, $v2
    and $9, $9, $13
    vmrg $v2, $v2, $v23
    beq $9, $0, resident_imem_1f3c
     and $10, $10, $12
resident_imem_1ba4:
    vsub $v4, $v3, $v1
    mfc2 $1, $v1[12]
    vsub $v5, $v2, $v1
    mfc2 $3, $v3[12]
    vsub $v8, $v1, $v2
    mfc2 $2, $v2[12]
    vsub $v7, $v1, $v3
    andi $9, $21, 0x200
    vsub $v6, $v3, $v2
    bne $9, $0, resident_imem_1bec
     vmudh $v29, $v5, $v4[0h]
    luv $v15[0], 0x8($4)
    vmadh $v29, $v4, $v8[0h]
    luv $v17[0], 0x8($4)
    vsar $v28, $v28, $v28[0]
    luv $v19[0], 0x8($4)
    vsar $v27, $v27, $v27[1]
    j resident_imem_1c08
resident_imem_1bec:
     vmov $v6[e14], $v5[4]
    luv $v15[0], 0x8($1)
    vmadh $v29, $v4, $v8[0h]
    luv $v17[0], 0x8($2)
    vsar $v28, $v28, $v28[0]
    luv $v19[0], 0x8($3)
    vsar $v27, $v27, $v27[1]
resident_imem_1c08:
    andi $19, $21, 0x2
    vmudm $v15, $v15, $v31[7]
    bne $19, $0, resident_imem_1c84
     lsv $v14[0], 0x12($1)
    vmudm $v17, $v17, $v31[7]
    lsv $v15[14], 0x4($1)
    vmudm $v19, $v19, $v31[7]
    lsv $v17[14], 0x4($2)
    vmov $v6[e15], $v4[4]
    lsv $v19[14], 0x4($3)
    vrcph $v11[e13], $v28[5]
    lsv $v16[14], 0x6($1)
    vrcpl $v12[e13], $v27[5]
    lsv $v18[14], 0x6($2)
    vrcph $v11[e13], $v28[1]
    lsv $v20[14], 0x6($3)
    vmudm $v9, $v6, $v31[4]
    addi $23, $23, 0x20
    vmadn $v10, $v31, $v31[0]
    lh $31, 0xBA($0)
    vmudn $v12, $v12, $v31[2]
    mfc2 $17, $v28[9]
    vmadh $v11, $v11, $v31[2]
    lb $18, 0x7($29)
    vrcp $v24[e12], $v6[5]
    lb $19, 0x12($29)
    vrcph $v23[e12], $v31[0]
    lw $14, 0x4($1)
    vrcp $v24[e14], $v5[5]
    j resident_imem_1d80
     vrcph $v23[e14], $v31[0]
resident_imem_1c84:
    lsv $v14[8], 0x12($2)
    vmudm $v17, $v17, $v31[7]
    lsv $v14[10], 0x12($3)
    vmudm $v19, $v19, $v31[7]
    lsv $v13[0], 0x10($1)
    vmov $v6[e15], $v4[4]
    lsv $v13[8], 0x10($2)
    vadd $v26, $v0, $v30[0]
    lsv $v13[10], 0x10($3)
    vrcph $v11[e13], $v28[5]
    llv $v26[0], 0xC($1)
    vrcpl $v12[e13], $v27[5]
    llv $v26[8], 0xC($2)
    vrcph $v11[e13], $v28[1]
    llv $v19[8], 0xC($3)
    vsubc $v29, $v14, $v14[4]
    lsv $v17[14], 0x4($2)
    vge $v28, $v13, $v13[4]
    lsv $v19[14], 0x4($3)
    vmrg $v27, $v14, $v14[4]
    lsv $v18[14], 0x6($2)
    vmudm $v9, $v6, $v31[4]
    lsv $v20[14], 0x6($3)
    vmadn $v10, $v31, $v31[0]
    vmov $v19[e14], $v30[0]
    vsubc $v29, $v27, $v14[5]
    vge $v28, $v28, $v13[5]
    vmrg $v27, $v27, $v14[5]
    vmudn $v12, $v12, $v31[2]
    vmadh $v11, $v11, $v31[2]
    vrcph $v29[e8], $v28[0]
    vrcpl $v14[e11], $v27[0]
    vrcph $v13[e11], $v31[0]
    vrcp $v24[e12], $v6[5]
    lb $18, 0x7($29)
    vrcph $v23[e12], $v31[0]
    vmudl $v29, $v14, $v14[3]
    vmadm $v29, $v13, $v14[3]
    vmadn $v14, $v14, $v13[3]
    vmadh $v13, $v13, $v13[3]
    vrcp $v24[e14], $v5[5]
    mfc2 $17, $v11[9]
    vrcph $v23[e14], $v31[0]
    lb $19, 0x12($29)
    vmudm $v29, $v26, $v14[0h]
    vmadh $v26, $v26, $v13[0h]
    addi $14, $0, 0x8F
    vmadn $v25, $v31, $v31[0]
    ctc2 $14, $vcc
    vmudm $v29, $v19, $v14[5]
    addi $23, $23, 0x20
    vmadh $v28, $v19, $v13[5]
    lh $31, 0xBA($0)
    vmadn $v27, $v31, $v31[0]
    sdv $v26[0], 0x0($23)
    vmrg $v17, $v17, $v26
    ldv $v15[8], 0x0($23)
    vmrg $v18, $v18, $v25
    lsv $v15[14], 0x4($1)
    vmrg $v19, $v19, $v28
    lsv $v16[14], 0x6($1)
    vmrg $v20, $v20, $v27
    lw $14, 0x4($1)
resident_imem_1d80:
    vrcp $v24[e15], $v4[5]
    lh $16, 0x0($1)
    vrcph $v23[e15], $v31[0]
    lh $15, 0x0($2)
    vsubc $v28, $v18, $v16
    ori $18, $18, 0xCC
    vsub $v27, $v17, $v15
    andi $17, $17, 0x80
    vsubc $v26, $v20, $v16
    or $17, $17, $19
    vsub $v25, $v19, $v15
    sb $18, -0x20($23)
    vmudl $v24, $v24, $v30[2]
    sb $17, -0x1F($23)
    vmadm $v23, $v23, $v30[2]
    sll $16, $16, 14
    vmadn $v24, $v31, $v31[0]
    sll $15, $15, 14
    vmudh $v5, $v5, $v31[1h]
    sw $15, -0x18($23)
    vmudh $v4, $v4, $v31[1h]
    sw $16, -0x10($23)
    vmudh $v8, $v8, $v31[1h]
    sw $16, -0x8($23)
    vmudh $v7, $v7, $v31[1h]
    ssv $v3[10], -0x1E($23)
    vmudl $v29, $v24, $v10
    ssv $v2[10], -0x1C($23)
    vmadm $v29, $v23, $v10
    ssv $v1[10], -0x1A($23)
    vmadn $v22, $v24, $v9
    sdv $v0[0], 0x10($23)
    vmadh $v21, $v23, $v9
    sdv $v0[0], 0x28($23)
    vmudl $v29, $v26, $v24[7]
    sdv $v0[0], 0x38($23)
    vmadm $v29, $v25, $v24[7]
    sdv $v15[0], 0x0($23)
    vmadn $v19, $v26, $v23[7]
    vmadh $v20, $v25, $v23[7]
    ssv $v22[8], -0x12($23)
    vcr $v21, $v21, $v30[6]
    ssv $v22[14], -0xA($23)
    vmudn $v29, $v26, $v5[5]
    ssv $v22[12], -0x2($23)
    vmadh $v29, $v25, $v5[5]
    sdv $v19[0], 0x30($23)
    vmadn $v29, $v28, $v7[5]
    sdv $v20[0], 0x20($23)
    vmadh $v29, $v27, $v7[5]
    ssv $v21[8], -0x14($23)
    vsar $v18, $v31, $v31[1]
    ssv $v21[14], -0xC($23)
    vsar $v17, $v31, $v31[0]
    ssv $v21[12], -0x4($23)
    vmudn $v29, $v28, $v4[4]
    addi $23, $23, 0x40
    vmadh $v29, $v27, $v4[4]
    sdv $v20[8], 0x20($23)
    vmadn $v29, $v26, $v8[4]
    sdv $v19[8], 0x30($23)
    vmadh $v29, $v25, $v8[4]
    sdv $v16[0], 0x10($23)
    vsar $v24, $v31, $v31[1]
    vsar $v23, $v31, $v31[0]
    vmudl $v29, $v18, $v12[5]
    sdv $v15[8], 0x0($23)
    vmadm $v29, $v17, $v12[5]
    sdv $v1[0], 0x8($23)
    vmadn $v18, $v18, $v11[5]
    ldv $v1[8], 0x8($23)
    vmadh $v17, $v17, $v11[5]
    andi $19, $18, 0x2
    vmudn $v19, $v19, $v30[4]
    andi $17, $18, 0x1
    vmadh $v20, $v20, $v30[4]
    sll $14, $14, 5
    vmudl $v29, $v24, $v12[5]
    sdv $v18[0], -0x28($23)
    vmadm $v29, $v23, $v12[5]
    sdv $v17[0], -0x38($23)
    vmadn $v24, $v24, $v11[5]
    blez $19, resident_imem_1ee4
     vmadh $v23, $v23, $v11[5]
    addi $23, $23, 0x40
    sdv $v18[8], -0x28($23)
    sdv $v17[8], -0x38($23)
    sdv $v24[8], -0x8($23)
    sdv $v23[8], -0x18($23)
resident_imem_1ee4:
    vmudn $v18, $v18, $v30[4]
    blez $17, resident_imem_1f4c
     vmov $v3[e12], $v3[0]
    vmadh $v17, $v17, $v30[4]
    sw $14, 0x0($23)
    vmudn $v24, $v24, $v30[4]
    addi $23, $23, 0x10
    vmadh $v23, $v23, $v30[4]
    ssv $v19[14], -0x6($23)
    vmov $v3[e13], $v3[1]
    ssv $v20[14], -0x8($23)
    vmov $v3[e14], $v3[2]
    ssv $v17[14], -0xC($23)
    vmov $v2[e12], $v2[0]
    ssv $v18[14], -0xA($23)
    vmov $v2[e13], $v2[1]
    ssv $v24[14], -0x2($23)
    vmov $v2[e14], $v2[2]
    beq $10, $0, resident_imem_1128
     ssv $v23[14], -0x4($23)
    j resident_imem_1ba4
     and $10, $0, $0
resident_imem_1f3c:
    vmov $v3[e12], $v3[0]
    beq $10, $0, resident_imem_109c
     sdv $v1[0], 0x0($23)
    ldv $v1[8], 0x0($23)
resident_imem_1f4c:
    vmov $v3[e13], $v3[1]
    beq $10, $0, resident_imem_1128
     sdv $v2[0], 0x0($23)
    vmov $v3[e14], $v3[2]
    ldv $v2[8], 0x0($23)
    j resident_imem_1ba4
     and $10, $0, $0
    nop
    nop
    nop
    nop
    nop
    nop
    jal resident_imem_1fc4
     lw $6, 0x128($0)
    mtc0 $6, $c9
    addi $19, $24, 0x0
    sw $24, 0xFD0($0)
    add $26, $26, $27
    sub $26, $26, $28
    sw $26, 0xFF0($0)
    addi $20, $0, 0x1080
    jal resident_imem_1fd4
     addi $18, $0, 0xF17
    lw $19, 0x10C($0)
    addi $20, $0, 0x0
    jal resident_imem_1fd4
     andi $18, $25, 0xFFFF
    addi $1, $0, 0xFC0
    addi $31, $0, 0x1080
resident_imem_1fc4:
    mfc0 $11, $c6
    bne $11, $0, resident_imem_1fc4
     nop
    jr $31
resident_imem_1fd4:
     add $17, $0, $0
resident_imem_1fd8:
    mfc0 $11, $c5
    bne $11, $0, resident_imem_1fd8
     nop
    mtc0 $20, $c0
    bgtz $17, resident_imem_1ff8
     mtc0 $19, $c1
    jr $31
     mtc0 $18, $c2
resident_imem_1ff8:
    jr $31
     mtc0 $18, $c3

# DMA block 1, storage +0x0F80, 136 bytes.
.org 0x04001000
low_imem:
    vrcph $v27[e11], $v29[3]
    vrcpl $v26[e11], $v28[3]
    vrcph $v27[e11], $v29[7]
    vrcpl $v26[e15], $v28[7]
    vrcph $v27[e15], $v31[0]
    vmudn $v26, $v26, $v31[2]
    vmadh $v27, $v27, $v31[2]
    vmadn $v26, $v31, $v31[0]
    lqv $v23[0], 0x60($0)
    vxor $v22, $v31, $v31
    vmudl $v24, $v26, $v28
    vmadm $v24, $v27, $v28
    vmadn $v24, $v26, $v29
    vmadh $v25, $v27, $v29
    vsubc $v24, $v22, $v24
    vsub $v25, $v23, $v25
    vmudl $v22, $v26, $v24
    vmadm $v23, $v27, $v24
    vmadn $v26, $v26, $v25
    vmadh $v27, $v27, $v25
    jr $31
     nop
    jal 0x04001FC4
     addi $27, $0, 0x940
    lw $25, 0x0($27)
    lw $24, 0x4($27)
    srl $1, $25, 29
    andi $1, $1, 0x6
    addi $27, $27, 0x8
    bgtz $1, 0x4001090
     andi $18, $25, 0x3FF
    addi $22, $0, 0xA80
    jal 0x0400110C
     add $19, $24, $0

# DMA block 2, storage +0x1008, 440 bytes.
.org 0x040018C0
overlay_2:
    beq $0, $0, overlay_2_18dc
     sh $31, 0x158($0)
    nop
    nop
    ori $30, $0, 0x18
    beq $0, $0, 0x40010F0
     lh $21, 0xA0($0)
overlay_2_18dc:
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop

# DMA block 3, storage +0x11C0, 408 bytes.
.org 0x040018C0
overlay_3:
    ori $30, $0, 0x10
    beq $0, $0, 0x40010F0
     lh $21, 0x100($0)
    lw $1, 0x12C($0)
    sw $15, 0x0($7)
    sw $16, 0x4($7)
    bltz $1, overlay_3_1964
     lpv $v4[0], 0x0($7)
    luv $v7[0], 0x1D0($1)
    vxor $v27, $v27, $v27
overlay_3_18e8:
    vge $v7, $v7, $v31[0]
    lpv $v5[0], 0x1C0($1)
    vadd $v27, $v27, $v7
    luv $v7[0], 0x1B0($1)
    vor $v20, $v6, $v31[0]
    vmulf $v6, $v4, $v5
    vadd $v3, $v6, $v6[1q]
    vadd $v6, $v3, $v6[2h]
    vmulf $v7, $v7, $v6[0h]
    bgtz $1, overlay_3_18e8
     addi $1, $1, -0x20
    suv $v27[0], 0x0($7)
    andi $8, $3, 0x4
    sb $15, 0x3($7)
    sb $16, 0x7($7)
    lw $15, 0x0($7)
    beq $8, $0, 0x4001434
     lw $16, 0x4($7)
    andi $8, $3, 0x8
    lpv $v7[0], 0x90($29)
    ldv $v6[0], 0xA0($0)
    vmadn $v20, $v7, $v20[0h]
    beq $8, $0, overlay_3_195c
     vmadm $v18, $v31, $v31[0]
    vmulf $v7, $v18, $v18
    vmulf $v7, $v7, $v18
    vmulf $v20, $v7, $v6[1]
    vmacf $v20, $v7, $v6[3]
    vmacf $v18, $v18, $v6[2]
overlay_3_195c:
    j 0x04001434
     vadd $v18, $v18, $v31[4]
overlay_3_1964:
    andi $1, $1, 0xFFF
    sw $1, 0x12C($0)
    jal 0x0400183C
     addi $8, $0, 0x380
    ori $8, $0, 0xF70
    stv $v8[2], 0x10($8)
    stv $v8[4], 0x20($8)
    stv $v8[12], 0x30($8)
    stv $v8[14], 0x40($8)
    ltv $v8[14], 0x10($8)
    ltv $v8[12], 0x20($8)
    ltv $v8[4], 0x30($8)
    ltv $v8[2], 0x40($8)
    sdv $v12[8], 0x10($8)
    sdv $v13[8], 0x20($8)
    sdv $v14[8], 0x30($8)
    ldv $v12[0], 0x10($8)
    ldv $v13[0], 0x20($8)
    ldv $v14[0], 0x30($8)
overlay_3_19b0:
    lpv $v5[0], 0x1B8($1)
    vmulf $v5, $v5, $v31[4]
    vmudn $v6, $v12, $v5[0h]
    vmadn $v6, $v13, $v5[1h]
    vmadn $v6, $v14, $v5[2h]
    vmadm $v3, $v31, $v31[0]
    vmudm $v6, $v3, $v31[2]
    vmacf $v3, $v8, $v5[0h]
    vmacf $v3, $v9, $v5[1h]
    vmacf $v3, $v10, $v5[2h]
    vmadn $v6, $v31, $v31[0]
    vmudl $v5, $v6, $v6
    vmadm $v5, $v3, $v6
    vmadn $v5, $v6, $v3
    vmadh $v26, $v3, $v3
    vaddc $v7, $v5, $v5[1q]
    vadd $v4, $v26, $v26[1q]
    vaddc $v7, $v5, $v7[0h]
    vadd $v4, $v26, $v4[0h]
    vrsqh $v11[e8], $v4[2]
    vrsql $v15[e8], $v7[2]
    vrsqh $v11[e8], $v31[0]
    vmudl $v15, $v15, $v30[3]
    vmadm $v11, $v11, $v30[3]
    vmadn $v15, $v31, $v31[0]
    vmudl $v7, $v6, $v15[0]
    vmadm $v7, $v3, $v15[0]
    vmadn $v7, $v6, $v11[0]
    vmadh $v4, $v3, $v11[0]
    vmadn $v7, $v31, $v31[0]
    ldv $v2[0], 0xF8($29)
    vge $v7, $v7, $v2[0]
    vlt $v7, $v7, $v2[1]
    vmudn $v7, $v7, $v2[2]
    spv $v7[0], 0x1C0($1)
    lw $8, 0x1C0($1)
    sw $8, 0x1C4($1)
    bgtz $1, overlay_3_19b0
     addi $1, $1, -0x20
    j 0x04001828
     lh $31, 0xA0($0)
    nop

# DMA block 4, storage +0x1358, 112 bytes.
.org 0x040018C0
yield_overlay:
    j yield_overlay_18e0
     nop
    nop
    jal 0x04001FC4
     ori $2, $0, 0x4000
    mtc0 $2, $c4
    break 0x0
    nop
yield_overlay_18e0:
    ori $2, $0, 0x1000
    lw $6, 0xFD0($0)
    sw $28, 0xB84($0)
    sw $27, 0xB88($0)
    sw $26, 0xB8C($0)
    sw $23, 0xB90($0)
    sw $6, 0xBFC($0)
    lw $19, 0x108($0)
    ori $20, $0, 0x0
    ori $18, $0, 0xBFF
    jal 0x04001FD8
     ori $17, $0, 0x1
    jal 0x04001FC4
     nop
    j 0x040010BC
     mtc0 $2, $c4
    nop
    nop
    addiu $0, $0, -0x4111
    nop

# End of the stored ELF text section, after the last DMA block.
.org 0x13C8
.balign 16
