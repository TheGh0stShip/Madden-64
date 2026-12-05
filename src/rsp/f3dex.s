# Nintendo SDK graphics microcode 1.21, gspF3DEX_fifo.
# Source reconstruction from the archived SDK object. See docs/assembly-provenance.md.
# Blocks occur in RDRAM storage order. Each .org sets the DMA execution address.
# Register syntax follows the N64 Decomp Kit RSP assembler.

# DMA block 0, storage +0x0000, 3968 bytes.
.org 0x04001080
resident_imem:
    j resident_imem_1738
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
    addi $28, $0, 0xAE0
    add $21, $0, $31
    addi $20, $0, 0x9A0
    add $19, $0, $26
    addi $26, $26, 0x140
    jal resident_imem_1fd4
     addi $18, $0, 0x13F
    jr $21
     addi $27, $0, 0x9A0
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
    add $21, $0, $31
    lw $19, 0x18($29)
    addi $18, $23, -0xCE0
    lw $23, 0x44($29)
    blez $18, resident_imem_11a4
     add $20, $19, $18
    sub $20, $23, $20
    bgez $20, resident_imem_1168
resident_imem_1148:
     mfc0 $20, $c11
    andi $20, $20, 0x400
    bne $20, $0, resident_imem_1148
resident_imem_1154:
     mfc0 $23, $c10
    lw $19, 0x40($29)
    beq $23, $19, resident_imem_1154
     nop
    mtc0 $19, $c8
resident_imem_1168:
    mfc0 $23, $c10
    sub $20, $19, $23
    bgez $20, resident_imem_1184
     add $20, $19, $18
    sub $20, $20, $23
    bgez $20, resident_imem_1168
     nop
resident_imem_1184:
    add $23, $19, $18
    addi $18, $18, -0x1
    addi $20, $0, 0xCE0
    jal resident_imem_1fd8
     addi $17, $0, 0x1
    jal resident_imem_1fc4
     sw $23, 0x18($29)
    mtc0 $23, $c9
resident_imem_11a4:
    jr $21
     addi $23, $0, 0xCE0
    andi $2, $2, 0xFE
    lh $2, 0x76($2)
    jr $2
     lbu $1, -0x1($27)
    lh $24, 0xBA($0)
resident_imem_11c0:
    lh $31, 0x396($0)
    lbu $1, -0x3($27)
    lbu $2, -0x2($27)
    lbu $3, -0x1($27)
resident_imem_11d0:
    lhu $1, 0x31E($1)
    lhu $2, 0x31E($2)
    lhu $3, 0x31E($3)
    jr $31
     addi $4, $1, 0x0
    jal resident_imem_11c0
     addi $24, $31, 0x0
    lbu $1, -0x7($27)
    lbu $2, -0x6($27)
    lbu $3, -0x5($27)
    lh $31, 0x396($0)
    j resident_imem_11d0
     lh $24, 0xBA($0)
    sbv $v31[6], 0x1C($29)
    lw $19, 0x24($29)
    lw $3, 0xFE0($0)
    addi $20, $0, 0x3E0
    sub $3, $3, $19
    bgez $3, resident_imem_109c
     addi $19, $19, -0x40
    jal resident_imem_1fd4
     addi $18, $0, 0x3F
    jal resident_imem_1fc4
     addi $3, $0, 0x460
    j resident_imem_15bc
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
    j resident_imem_1280
     addi $7, $29, 0x8
    addi $7, $29, 0xC
resident_imem_1280:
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
    j resident_imem_1374
     lw $24, 0xC($29)
    lhu $25, 0x31E($25)
    lhu $24, 0x31E($24)
    ori $2, $0, 0x7070
resident_imem_12c4:
    lh $3, 0x24($25)
    and $2, $2, $3
    bne $25, $24, resident_imem_12c4
     addi $25, $25, 0x28
    beq $2, $0, resident_imem_109c
     lb $2, 0x38($29)
    addi $2, $2, -0x4
    bltz $2, resident_imem_10bc
     addi $3, $2, 0x398
    lw $26, 0x0($3)
    sb $2, 0x38($29)
    j resident_imem_109c
     addi $28, $27, 0x0
    lhu $25, 0x31E($25)
    lw $25, 0x1C($25)
    sub $25, $25, $24
    bgtz $25, resident_imem_109c
     lw $24, -0x4($29)
    j resident_imem_1708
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
    lhu $3, 0x31E($25)
    add $3, $3, $2
    j resident_imem_109c
     sw $24, 0x0($3)
    j resident_imem_10ac
     sw $24, -0x4($29)
    j resident_imem_1374
     lw $25, -0x4($29)
    sra $2, $25, 24
    addi $2, $2, 0x3
    bltz $2, resident_imem_1374
     addi $2, $2, 0x18
    jal resident_imem_110c
     add $19, $24, $0
    add $24, $19, $0
resident_imem_1374:
    sw $25, 0x0($23)
    sw $24, 0x4($23)
    jal resident_imem_1128
     addi $23, $23, 0x8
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
    ldv $v2[0], 0x0($22)
    ldv $v2[8], 0x10($22)
    srl $9, $9, 2
    jal resident_imem_1660
     lhu $7, 0x31E($1)
    llv $v17[0], 0x14($29)
    jal resident_imem_1688
     llv $v17[8], 0x14($29)
resident_imem_13d4:
    vmudn $v28, $v12, $v2[0h]
    llv $v18[0], 0x8($22)
    vmadh $v28, $v8, $v2[0h]
    lw $15, 0xC($22)
    vmadn $v28, $v13, $v2[1h]
    lw $16, 0x1C($22)
    vmadh $v28, $v9, $v2[1h]
    andi $1, $3, 0x2
    vmadn $v28, $v14, $v2[2h]
    vmadh $v28, $v10, $v2[2h]
    vmadn $v28, $v15, $v31[1]
    llv $v18[8], 0x18($22)
    vmadh $v29, $v11, $v31[1]
    bne $1, $0, resident_imem_172c
     addi $22, $22, 0x20
    vmudm $v18, $v18, $v17
    lsv $v21[0], 0x76($0)
    vmudn $v20, $v28, $v21[0]
    vmadh $v21, $v29, $v21[0]
    vch $v3, $v29, $v29[3h]
    vcl $v3, $v28, $v28[3h]
    cfc2 $13, $vcc
    vch $v3, $v29, $v21[3h]
    vcl $v3, $v28, $v20[3h]
    andi $8, $13, 0x707
    andi $13, $13, 0x7070
    sll $8, $8, 4
    sll $13, $13, 16
    or $13, $13, $8
    cfc2 $14, $vcc
    andi $8, $14, 0x707
    vadd $v21, $v29, $v31[0]
    andi $14, $14, 0x7070
    vadd $v20, $v28, $v31[0]
    sll $14, $14, 12
    vmudl $v28, $v28, $v19[0]
    or $8, $8, $14
    vmadm $v29, $v29, $v19[0]
    or $8, $8, $13
    vmadn $v28, $v31, $v31[0]
    jal 0x04001000
     sh $8, 0x24($7)
    vge $v6, $v27, $v31[0]
    sdv $v21[0], 0x0($7)
    vmrg $v6, $v27, $v30[0]
    sdv $v20[0], 0x8($7)
    vmudl $v5, $v20, $v26[3h]
    vmadm $v5, $v21, $v26[3h]
    vmadn $v5, $v20, $v6[3h]
    vmadh $v4, $v21, $v6[3h]
    addi $9, $9, -0x2
    vmudl $v5, $v5, $v19[0]
    vmadm $v4, $v4, $v19[0]
    vmadn $v5, $v31, $v31[0]
    andi $12, $3, 0x1
    ldv $v2[0], 0x0($22)
    vmudh $v7, $v1, $v31[1]
    ldv $v2[8], 0x10($22)
    vmadn $v7, $v5, $v0
    ldv $v29[0], 0x28($0)
    vmadh $v6, $v4, $v0
    ldv $v29[8], 0x28($0)
    vmadn $v7, $v31, $v31[0]
    vge $v6, $v6, $v29[1q]
    sw $15, 0x10($7)
    beq $12, $0, resident_imem_1508
     vlt $v6, $v6, $v29[0q]
    lqv $v3[0], 0x390($0)
    vmudn $v5, $v5, $v3[0]
    vmadh $v4, $v4, $v3[0]
    vadd $v4, $v4, $v3[1]
    vge $v4, $v4, $v31[0]
    vlt $v4, $v4, $v3[2]
    sbv $v4[5], 0x13($7)
    sw $16, 0x18($7)
    sbv $v4[13], 0x1B($7)
    lw $16, 0x18($7)
resident_imem_1508:
    slv $v18[0], 0x14($7)
    sdv $v6[0], 0x18($7)
    ssv $v7[4], 0x1E($7)
    ssv $v27[6], 0x20($7)
    bltz $9, resident_imem_154c
     ssv $v26[6], 0x22($7)
    sdv $v21[8], 0x28($7)
    sdv $v20[8], 0x30($7)
    slv $v18[8], 0x3C($7)
    sw $16, 0x38($7)
    sdv $v6[8], 0x40($7)
    ssv $v7[12], 0x46($7)
    ssv $v27[14], 0x48($7)
    ssv $v26[14], 0x4A($7)
    sw $8, 0x4C($7)
    addi $7, $7, 0x50
    bgtz $9, resident_imem_13d4
resident_imem_154c:
     lh $8, 0x106($0)
    jr $8
     andi $8, $1, 0x1
    sbv $v31[6], 0x1C($29)
    bne $8, $0, resident_imem_15cc
     andi $7, $1, 0x2
    addi $20, $0, 0x3E0
    andi $8, $1, 0x4
    beq $8, $0, resident_imem_1598
     lqv $v26[0], 0x30($22)
    lw $19, 0x24($29)
    lw $8, 0x4C($29)
    addi $17, $0, 0x1
    addi $1, $19, 0x40
    beq $19, $8, resident_imem_1598
     addi $12, $0, 0x3F
    jal resident_imem_1fd8
     sw $1, 0x24($29)
    jal resident_imem_1fc4
resident_imem_1598:
     lqv $v28[0], 0x10($22)
    beq $7, $0, resident_imem_15d8
     lqv $v27[0], 0x20($22)
    sqv $v26[0], 0x30($20)
    lqv $v29[0], 0x0($22)
    sqv $v28[0], 0x10($20)
resident_imem_15b0:
    addi $3, $0, 0x460
    sqv $v27[0], 0x20($20)
    sqv $v29[0], 0x0($20)
resident_imem_15bc:
    addi $1, $0, 0x3E0
    addi $2, $0, 0x420
    j resident_imem_15fc
     lh $31, 0xBA($0)
resident_imem_15cc:
    lqv $v26[0], 0x30($22)
    j resident_imem_1598
     addi $20, $0, 0x420
resident_imem_15d8:
    addiu $3, $0, 0xDE0
    addu $1, $0, $22
    jal resident_imem_15fc
     addu $2, $0, $20
    sqv $v6[0], 0x30($20)
    sqv $v5[0], 0x10($20)
    lqv $v27[0], 0x0($3)
    j resident_imem_15b0
     lqv $v29[0], -0x20($3)
resident_imem_15fc:
    addi $19, $3, 0x10
resident_imem_1600:
    vmudh $v5, $v31, $v31[0]
    addi $18, $1, 0x8
resident_imem_1608:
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
    bne $1, $18, resident_imem_1608
     vmadn $v6, $v31, $v31[0]
    addi $2, $2, -0x20
    addi $1, $1, 0x8
    sqv $v5[0], 0x0($3)
    sqv $v6[0], 0x20($3)
    bne $3, $19, resident_imem_1600
     addi $3, $3, 0x10
    jr $31
     nop
resident_imem_1660:
    addi $8, $0, 0x380
    lqv $v3[0], 0x50($0)
    lsv $v19[0], 0x2($29)
    lh $3, 0x4($29)
    ldv $v0[0], 0x0($8)
    ldv $v1[0], 0x8($8)
    ldv $v0[8], 0x0($8)
    ldv $v1[8], 0x8($8)
    jr $31
     vmudh $v0, $v0, $v3
resident_imem_1688:
    addi $8, $0, 0x460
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
    bgtz $1, resident_imem_1708
     lb $2, 0x38($29)
    addi $4, $2, -0x44
    bgtz $4, resident_imem_109c
     addi $3, $2, 0x398
    addi $2, $2, 0x4
    add $26, $26, $27
    sub $26, $26, $28
    sw $26, 0x0($3)
    sb $2, 0x38($29)
resident_imem_1708:
    jal resident_imem_110c
     add $19, $24, $0
    add $26, $19, $0
    j resident_imem_109c
     addi $28, $27, 0x0
    nop
resident_imem_1720:
    ori $30, $0, 0x10
    beq $0, $0, resident_imem_10f0
     lh $21, 0x100($0)
resident_imem_172c:
    ori $30, $0, 0x18
    beq $0, $0, resident_imem_10f0
     lh $21, 0xA0($0)
resident_imem_1738:
    ori $2, $0, 0x2800
    mtc0 $2, $c4
    lqv $v31[0], 0x30($0)
    lqv $v30[0], 0x40($0)
    lw $4, 0xFC4($0)
    andi $4, $4, 0x1
    bne $4, $0, resident_imem_182c
     sw $0, 0xFC4($0)
    lw $23, 0x28($1)
    lw $3, 0x2C($1)
    sw $23, 0x40($29)
    sw $3, 0x44($29)
    mfc0 $4, $c11
    andi $4, $4, 0x1
    bne $4, $0, resident_imem_179c
     mfc0 $4, $c9
    sub $23, $23, $4
    bgtz $23, resident_imem_179c
     mfc0 $5, $c10
    beq $5, $0, resident_imem_179c
     nop
    beq $5, $4, resident_imem_179c
     nop
    j resident_imem_17b8
     ori $3, $4, 0x0
resident_imem_179c:
    mfc0 $4, $c11
    andi $4, $4, 0x400
    bne $4, $0, resident_imem_179c
     addi $4, $0, 0x1
    mtc0 $4, $c11
    mtc0 $3, $c8
    mtc0 $3, $c9
resident_imem_17b8:
    sw $3, 0x18($29)
    addi $23, $0, 0xCE0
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
resident_imem_182c:
    jal resident_imem_10ec
     addi $30, $0, 0x8
    lw $23, 0xBF0($0)
    lw $28, 0xBE4($0)
    lw $27, 0xBE8($0)
    j resident_imem_109c
     lw $26, 0xBEC($0)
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
    lh $11, 0x24($3)
    lh $8, 0x24($2)
    lh $9, 0x24($1)
    and $12, $11, $8
    or $11, $11, $8
    and $12, $12, $9
    andi $12, $12, 0x7070
    bne $12, $0, resident_imem_1f1c
     or $11, $11, $9
    andi $11, $11, 0x4343
    bne $11, $0, resident_imem_1720
     llv $v13[0], 0x18($1)
    llv $v14[0], 0x18($2)
    llv $v15[0], 0x18($3)
    lw $13, 0x4($29)
    addi $8, $0, 0xBE0
    lsv $v21[0], 0x2($29)
    lsv $v5[0], 0x6($1)
    vsub $v10, $v14, $v13
    lsv $v6[0], 0xE($1)
    vsub $v9, $v15, $v13
    lsv $v5[2], 0x6($2)
    vsub $v12, $v13, $v14
    lsv $v6[2], 0xE($2)
    lsv $v5[4], 0x6($3)
    lsv $v6[4], 0xE($3)
    vmudh $v16, $v9, $v10[1]
    lh $9, 0x1A($1)
    vmadh $v16, $v12, $v9[1]
    lh $10, 0x1A($2)
    vsar $v28, $v28, $v28[1]
    lh $11, 0x1A($3)
    vsar $v29, $v29, $v29[0]
    sll $15, $13, 18
    mfc2 $17, $v16[0]
    sh $1, 0xBE0($0)
    sh $2, 0xBE2($0)
    and $15, $17, $15
    bltz $15, resident_imem_1f18
     sh $3, 0xBE4($0)
    slt $7, $11, $10
    slt $12, $10, $9
    add $7, $7, $7
    add $7, $7, $12
    slt $12, $9, $11
    add $7, $7, $7
    add $7, $7, $12
    lbu $3, 0x360($7)
    lbu $2, 0x367($7)
    lbu $1, 0x36E($7)
    lh $3, 0xBE0($3)
    lh $2, 0xBE0($2)
    lh $1, 0xBE0($1)
    lbu $12, 0x375($7)
    llv $v15[0], 0x18($3)
    llv $v14[0], 0x18($2)
    blez $12, resident_imem_1a30
     llv $v13[0], 0x18($1)
    vsubc $v28, $v31, $v28
    vsub $v29, $v31, $v29
resident_imem_1a30:
    beq $17, $0, resident_imem_1f1c
     vsub $v4, $v15, $v14
    sll $14, $13, 19
    vsub $v10, $v14, $v13
    nor $14, $14, $0
    vsub $v9, $v15, $v13
    or $14, $17, $14
    vmov $v29[e11], $v29[0]
    bgez $14, resident_imem_1f18
     vmov $v28[e11], $v28[0]
    ssv $v15[2], 0x2($23)
    vmov $v4[e10], $v10[0]
    ssv $v14[2], 0x4($23)
    vmov $v4[e11], $v10[1]
    ssv $v13[2], 0x6($23)
    vmov $v4[e12], $v9[0]
    mfc2 $6, $v29[5]
    vmov $v4[e13], $v9[1]
    jal 0x04001000
     vmudn $v2, $v13, $v31[4]
    lb $5, 0x7($29)
    vmudm $v9, $v4, $v31[4]
    vmadn $v10, $v31, $v31[0]
    andi $6, $6, 0x80
    vrcp $v8[e9], $v4[1]
    ori $5, $5, 0xC8
    vrcph $v7[e9], $v31[0]
    lb $7, 0x12($29)
    vrcp $v8[e11], $v4[3]
    vrcph $v7[e11], $v31[0]
    vrcp $v8[e13], $v4[5]
    vrcph $v7[e13], $v31[0]
    or $6, $6, $7
    vmudl $v8, $v8, $v30[4]
    sb $5, 0x0($23)
    vmadm $v7, $v7, $v30[4]
    sb $6, 0x1($23)
    vmadn $v8, $v31, $v31[0]
    vmudh $v4, $v4, $v31[5]
    lsv $v12[0], 0x18($2)
    vmudl $v6, $v6, $v21[0]
    lsv $v12[4], 0x18($1)
    vmadm $v5, $v5, $v21[0]
    lsv $v12[8], 0x18($1)
    vmadn $v6, $v31, $v31[0]
    vmudl $v1, $v8, $v10[0q]
    vmadm $v1, $v7, $v10[0q]
    vmadn $v1, $v8, $v9[0q]
    vmadh $v0, $v7, $v9[0q]
    vmadn $v1, $v31, $v31[0]
    sw $3, 0x0($8)
    vmudl $v8, $v8, $v31[4]
    vmadm $v7, $v7, $v31[4]
    vmadn $v8, $v31, $v31[0]
    vmudl $v1, $v1, $v31[4]
    vmadm $v0, $v0, $v31[4]
    vmadn $v1, $v31, $v31[0]
    vand $v16, $v1, $v30[1]
    vmudm $v12, $v12, $v31[4]
    sw $2, 0x4($8)
    vmadn $v13, $v31, $v31[0]
    sw $1, 0x8($8)
    vcr $v0, $v0, $v30[6]
    ssv $v12[0], 0x8($23)
    vmudl $v11, $v16, $v2[1]
    ssv $v13[0], 0xA($23)
    vmadm $v10, $v0, $v2[1]
    ssv $v0[2], 0xC($23)
    vmadn $v11, $v31, $v31[0]
    ssv $v1[2], 0xE($23)
    andi $7, $5, 0x2
    addi $15, $8, 0x8
    addi $16, $8, 0x10
    vsubc $v3, $v13, $v11[1q]
    ssv $v0[10], 0x14($23)
    vsub $v9, $v12, $v10[1q]
    ssv $v1[10], 0x16($23)
    vsubc $v21, $v6, $v6[1]
    ssv $v0[6], 0x1C($23)
    vlt $v19, $v5, $v5[1]
    ssv $v1[6], 0x1E($23)
    vmrg $v20, $v6, $v6[1]
    ssv $v9[8], 0x10($23)
    vsubc $v21, $v20, $v6[2]
    ssv $v3[8], 0x12($23)
    vlt $v19, $v19, $v5[2]
    ssv $v9[4], 0x18($23)
    vmrg $v20, $v20, $v6[2]
    ssv $v3[4], 0x1A($23)
    addi $23, $23, 0x20
    blez $7, resident_imem_1c60
     vmudl $v20, $v20, $v30[5]
    lw $14, 0x0($15)
    vmadm $v19, $v19, $v30[5]
    lw $17, -0x4($15)
    vmadn $v20, $v31, $v31[0]
    lw $18, -0x8($15)
    llv $v9[0], 0x14($14)
    llv $v9[8], 0x14($17)
    llv $v22[0], 0x14($18)
    lsv $v11[0], 0x22($14)
    lsv $v12[0], 0x20($14)
    lsv $v11[8], 0x22($17)
    vmov $v9[e10], $v30[0]
    lsv $v12[8], 0x20($17)
    vmov $v9[e14], $v30[0]
    lsv $v24[0], 0x22($18)
    vmov $v22[e10], $v30[0]
    lsv $v25[0], 0x20($18)
    vmudl $v6, $v11, $v20[0]
    vmadm $v6, $v12, $v20[0]
    ssv $v19[0], 0x44($8)
    vmadn $v6, $v11, $v19[0]
    ssv $v20[0], 0x4C($8)
    vmadh $v5, $v12, $v19[0]
    vmudl $v16, $v24, $v20[0]
    vmadm $v16, $v25, $v20[0]
    vmadn $v20, $v24, $v19[0]
    vmadh $v19, $v25, $v19[0]
    vmudm $v16, $v9, $v6[0h]
    vmadh $v9, $v9, $v5[0h]
    vmadn $v10, $v31, $v31[0]
    vmudm $v16, $v22, $v20[0]
    vmadh $v22, $v22, $v19[0]
    vmadn $v23, $v31, $v31[0]
    sdv $v9[8], 0x10($16)
    sdv $v10[8], 0x18($16)
    sdv $v9[0], 0x0($16)
    sdv $v10[0], 0x8($16)
    sdv $v22[0], 0x20($16)
    sdv $v23[0], 0x28($16)
    vabs $v9, $v9, $v9
    llv $v19[0], 0x10($16)
    vabs $v22, $v22, $v22
    llv $v20[0], 0x18($16)
    vabs $v19, $v19, $v19
    vge $v17, $v9, $v22
    vmrg $v18, $v10, $v23
    vge $v17, $v17, $v19
    vmrg $v18, $v18, $v20
resident_imem_1c60:
    slv $v17[0], 0x40($8)
    slv $v18[0], 0x48($8)
    andi $7, $5, 0x7
    blez $7, resident_imem_1f10
     vxor $v18, $v31, $v31
    luv $v25[0], 0x10($3)
    vadd $v16, $v18, $v30[5]
    luv $v15[0], 0x10($1)
    vadd $v24, $v18, $v30[5]
    andi $7, $13, 0x200
    vadd $v5, $v18, $v30[5]
    bgtz $7, resident_imem_1ca0
     luv $v23[0], 0x10($2)
    luv $v25[0], 0x10($4)
    luv $v15[0], 0x10($4)
    luv $v23[0], 0x10($4)
resident_imem_1ca0:
    vmudm $v25, $v25, $v31[7]
    vmudm $v15, $v15, $v31[7]
    vmudm $v23, $v23, $v31[7]
    ldv $v16[8], 0x18($8)
    ldv $v15[8], 0x10($8)
    ldv $v24[8], 0x28($8)
    ldv $v23[8], 0x20($8)
    ldv $v5[8], 0x38($8)
    ldv $v25[8], 0x30($8)
    lsv $v16[14], 0x1E($1)
    lsv $v15[14], 0x1C($1)
    lsv $v24[14], 0x1E($2)
    lsv $v23[14], 0x1C($2)
    lsv $v5[14], 0x1E($3)
    lsv $v25[14], 0x1C($3)
    vsubc $v12, $v24, $v16
    vsub $v11, $v23, $v15
    vsubc $v20, $v16, $v5
    vsub $v19, $v15, $v25
    vsubc $v10, $v5, $v16
    vsub $v9, $v25, $v15
    vsubc $v22, $v16, $v24
    vsub $v21, $v15, $v23
    vmudn $v6, $v10, $v4[3]
    vmadh $v6, $v9, $v4[3]
    vmadn $v6, $v22, $v4[5]
    vmadh $v6, $v21, $v4[5]
    vsar $v9, $v9, $v9[0]
    vsar $v10, $v10, $v10[1]
    vmudn $v6, $v12, $v4[4]
    vmadh $v6, $v11, $v4[4]
    vmadn $v6, $v20, $v4[2]
    vmadh $v6, $v19, $v4[2]
    vsar $v11, $v11, $v11[0]
    vsar $v12, $v12, $v12[1]
    vmudl $v6, $v10, $v26[3]
    vmadm $v6, $v9, $v26[3]
    vmadn $v10, $v10, $v27[3]
    vmadh $v9, $v9, $v27[3]
    vmudl $v6, $v12, $v26[3]
    vmadm $v6, $v11, $v26[3]
    vmadn $v12, $v12, $v27[3]
    sdv $v9[0], 0x8($23)
    vmadh $v11, $v11, $v27[3]
    sdv $v10[0], 0x18($23)
    vmudn $v6, $v12, $v31[1]
    vmadh $v6, $v11, $v31[1]
    vmadl $v6, $v10, $v1[5]
    vmadm $v6, $v9, $v1[5]
    vmadn $v14, $v10, $v0[5]
    sdv $v11[0], 0x28($23)
    vmadh $v13, $v9, $v0[5]
    sdv $v12[0], 0x38($23)
    vmudl $v28, $v14, $v2[1]
    sdv $v13[0], 0x20($23)
    vmadm $v6, $v13, $v2[1]
    sdv $v14[0], 0x30($23)
    vmadn $v28, $v31, $v31[0]
    vsubc $v18, $v16, $v28
    vsub $v17, $v15, $v6
    andi $7, $5, 0x4
    blez $7, resident_imem_1da8
     andi $7, $5, 0x2
    addi $23, $23, 0x40
    sdv $v17[0], -0x40($23)
    sdv $v18[0], -0x30($23)
resident_imem_1da8:
    blez $7, resident_imem_1ea4
     andi $7, $5, 0x1
    addi $16, $0, 0x800
    mtc2 $16, $v19[0]
    vabs $v24, $v9, $v9
    ldv $v20[8], 0x40($8)
    vabs $v25, $v11, $v11
    ldv $v21[8], 0x48($8)
    vmudm $v24, $v24, $v19[0]
    vmadn $v26, $v31, $v31[0]
    vmudm $v25, $v25, $v19[0]
    vmadn $v27, $v31, $v31[0]
    vmudl $v21, $v21, $v19[0]
    vmadm $v20, $v20, $v19[0]
    vmadn $v21, $v31, $v31[0]
    vmudn $v26, $v26, $v31[2]
    vmadh $v24, $v24, $v31[2]
    vmadn $v26, $v31, $v31[0]
    vmadn $v23, $v27, $v31[1]
    vmadh $v22, $v25, $v31[1]
    vmadn $v6, $v21, $v31[1]
    vmadh $v5, $v20, $v31[1]
    vsubc $v23, $v6, $v6[5]
    vge $v5, $v5, $v5[5]
    vmrg $v6, $v6, $v6[5]
    vsubc $v23, $v6, $v6[6]
    vge $v5, $v5, $v5[6]
    vmrg $v6, $v6, $v6[6]
    vmudl $v6, $v6, $v30[3]
    vmadm $v5, $v5, $v30[3]
    vmadn $v6, $v31, $v31[0]
    vrcph $v23[e8], $v5[4]
    vrcpl $v6[e8], $v6[4]
    vrcph $v5[e8], $v31[0]
    vmudn $v6, $v6, $v31[2]
    vmadh $v5, $v5, $v31[2]
    vlt $v5, $v5, $v31[1]
    vmrg $v6, $v6, $v31[0]
    vmudl $v20, $v18, $v6[0]
    vmadm $v20, $v17, $v6[0]
    vmadn $v20, $v18, $v5[0]
    vmadh $v19, $v17, $v5[0]
    vmudl $v22, $v10, $v6[0]
    vmadm $v22, $v9, $v6[0]
    vmadn $v22, $v10, $v5[0]
    sdv $v19[8], 0x0($23)
    vmadh $v21, $v9, $v5[0]
    sdv $v20[8], 0x10($23)
    vmudl $v24, $v12, $v6[0]
    vmadm $v24, $v11, $v6[0]
    vmadn $v24, $v12, $v5[0]
    sdv $v21[8], 0x8($23)
    vmadh $v23, $v11, $v5[0]
    sdv $v22[8], 0x18($23)
    vmudl $v26, $v14, $v6[0]
    vmadm $v26, $v13, $v6[0]
    vmadn $v26, $v14, $v5[0]
    sdv $v23[8], 0x28($23)
    vmadh $v25, $v13, $v5[0]
    sdv $v24[8], 0x38($23)
    addi $23, $23, 0x40
    sdv $v25[8], -0x20($23)
    sdv $v26[8], -0x10($23)
resident_imem_1ea4:
    blez $7, resident_imem_1f10
     vmudn $v14, $v14, $v30[4]
    vmadh $v13, $v13, $v30[4]
    vmadn $v14, $v31, $v31[0]
    vmudn $v16, $v16, $v30[4]
    vmadh $v15, $v15, $v30[4]
    vmadn $v16, $v31, $v31[0]
    ssv $v13[14], 0x8($23)
    vmudn $v10, $v10, $v30[4]
    ssv $v14[14], 0xA($23)
    vmadh $v9, $v9, $v30[4]
    vmadn $v10, $v31, $v31[0]
    vmudn $v12, $v12, $v30[4]
    vmadh $v11, $v11, $v30[4]
    vmadn $v12, $v31, $v31[0]
    ssv $v9[14], 0x4($23)
    vmudl $v28, $v14, $v2[1]
    ssv $v10[14], 0x6($23)
    vmadm $v6, $v13, $v2[1]
    ssv $v11[14], 0xC($23)
    vmadn $v28, $v31, $v31[0]
    ssv $v12[14], 0xE($23)
    vsubc $v18, $v16, $v28
    vsub $v17, $v15, $v6
    addi $23, $23, 0x10
    ssv $v17[14], -0x10($23)
    ssv $v18[14], -0xE($23)
resident_imem_1f10:
    jal resident_imem_1128
     addi $31, $24, 0x0
resident_imem_1f18:
    addi $31, $0, 0x0
resident_imem_1f1c:
    jr $24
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
     addi $27, $0, 0x9A0
    lw $25, 0x0($27)
    lw $24, 0x4($27)
    srl $1, $25, 29
    andi $1, $1, 0x6
    addi $27, $27, 0x8
    bgtz $1, 0x4001090
     andi $18, $25, 0x3FF
    addi $22, $0, 0xAE0
    jal 0x0400110C
     add $19, $24, $0

# DMA block 2, storage +0x1008, 544 bytes.
.org 0x04001720
overlay_2:
    beq $0, $0, overlay_2_173c
     sh $31, 0x158($0)
    nop
    nop
    ori $30, $0, 0x18
    beq $0, $0, 0x40010F0
     lh $21, 0xA0($0)
overlay_2_173c:
    sh $3, 0xC40($0)
    sh $2, 0xC42($0)
    sh $1, 0xC44($0)
    sh $0, 0xC46($0)
    ori $7, $0, 0xDB8
    ori $30, $0, 0xC40
    ori $6, $0, 0xC
    or $5, $30, $30
    xori $30, $30, 0x14
overlay_2_1760:
    beq $6, $0, overlay_2_190c
     lh $11, 0xA6($6)
    addi $6, $6, -0x2
    ori $17, $0, 0x0
    or $18, $0, $0
    ori $2, $5, 0x0
    j overlay_2_178c
     addi $14, $30, 0x2
overlay_2_1780:
    and $8, $8, $11
    beq $8, $18, overlay_2_17bc
     addi $2, $2, 0x2
overlay_2_178c:
    or $20, $10, $0
    sh $10, 0x0($14)
    addi $14, $14, 0x2
overlay_2_1798:
    lh $10, 0x0($2)
    bne $10, $0, overlay_2_1780
     lh $8, 0x24($10)
    addi $8, $17, -0x2
    bgtz $8, overlay_2_1798
     ori $2, $5, 0x0
    beq $8, $0, overlay_2_1760
     nop
    jr $24
overlay_2_17bc:
     xor $18, $18, $11
    lh $8, 0xF6($17)
    addi $17, $17, 0x2
    jr $8
     lh $8, 0x102($0)
    mtc2 $10, $v13[0]
    or $10, $20, $0
    mfc2 $20, $v13[0]
    ori $14, $30, 0x0
    lh $8, 0xF8($0)
    sh $8, 0x106($0)
    addi $7, $7, 0x28
    sh $7, 0x0($14)
    sh $0, 0x2($14)
    ldv $v9[0], 0x0($10)
    ldv $v10[0], 0x8($10)
    ldv $v4[0], 0x0($20)
    ldv $v5[0], 0x8($20)
    sll $8, $6, 2
    ldv $v1[0], 0x70($8)
    vmudh $v0, $v1, $v31[3]
    vmudn $v12, $v5, $v1
    vmadh $v11, $v4, $v1
    vmadn $v12, $v31, $v31[0]
    vmadn $v28, $v10, $v0
    vmadh $v29, $v9, $v0
    vmadn $v28, $v31, $v31[0]
    vaddc $v26, $v28, $v28[0q]
    vadd $v27, $v29, $v29[0q]
    vaddc $v28, $v26, $v26[1h]
    vadd $v29, $v27, $v27[1h]
    mfc2 $8, $v29[6]
    vrcph $v7[e11], $v29[3]
    vrcpl $v3[e11], $v28[3]
    vrcph $v7[e11], $v31[0]
    vmudn $v3, $v3, $v31[2]
    bgez $8, overlay_2_185c
     vmadh $v7, $v7, $v31[2]
    vmudn $v3, $v3, $v31[3]
    vmadh $v7, $v7, $v31[3]
overlay_2_185c:
    veq $v7, $v7, $v31[0]
    vmrg $v3, $v3, $v31[3]
    vmudl $v28, $v28, $v3[3]
    vmadm $v29, $v29, $v3[3]
    jal 0x04001000
     vmadn $v28, $v31, $v31[0]
    vaddc $v28, $v12, $v12[0q]
    vadd $v29, $v11, $v11[0q]
    vaddc $v12, $v28, $v28[1h]
    vadd $v11, $v29, $v29[1h]
    vmudl $v15, $v12, $v26
    vmadm $v15, $v11, $v26
    vmadn $v15, $v12, $v27
    vmadh $v8, $v11, $v27
    vmudl $v28, $v31, $v31[5]
    vmadl $v15, $v15, $v3[3]
    vmadm $v8, $v8, $v3[3]
    vmadn $v15, $v31, $v31[0]
    veq $v8, $v8, $v31[0]
    vmrg $v15, $v15, $v31[3]
    vne $v15, $v15, $v31[0]
    vmrg $v15, $v15, $v31[1]
    vnxor $v8, $v15, $v31[0]
    vaddc $v8, $v8, $v31[1]
    vadd $v29, $v29, $v29
    vmudl $v28, $v5, $v8[3h]
    vmadm $v29, $v4, $v8[3h]
    vmadl $v28, $v10, $v15[3h]
    vmadm $v29, $v9, $v15[3h]
    vmadn $v28, $v31, $v31[0]
    luv $v12[0], 0x10($10)
    luv $v11[0], 0x10($20)
    llv $v12[8], 0x14($10)
    llv $v11[8], 0x14($20)
    vmudm $v18, $v12, $v15[3]
    vmadm $v18, $v11, $v8[3]
    suv $v18[0], 0x0($7)
    sdv $v18[8], 0x8($7)
    ldv $v18[0], 0x8($7)
    jal 0x04001660
     lw $15, 0x0($7)
    mfc2 $10, $v13[0]
    j 0x04001414
     ori $9, $0, 0x1
overlay_2_190c:
    lh $8, 0x0($5)
    sh $5, 0x106($0)
    addi $30, $24, 0x0
    lh $24, 0xFE($0)
    sh $8, 0xB4($0)
    lh $8, 0x106($0)
    lh $3, 0xB4($0)
    lh $2, 0x2($8)
    lh $1, 0x4($8)
    addi $8, $8, 0x2
    bne $1, $0, 0x400196C
     sh $8, 0x106($0)
    jalr $31, $30

# DMA block 3, storage +0x1228, 408 bytes.
.org 0x04001720
overlay_3:
    ori $30, $0, 0x10
    beq $0, $0, 0x40010F0
     lh $21, 0x100($0)
    lw $1, 0x12C($0)
    sw $15, 0x0($7)
    sw $16, 0x4($7)
    bltz $1, overlay_3_17c4
     lpv $v4[0], 0x0($7)
    luv $v7[0], 0x1D0($1)
    vxor $v27, $v27, $v27
overlay_3_1748:
    vge $v7, $v7, $v31[0]
    lpv $v5[0], 0x1C0($1)
    vadd $v27, $v27, $v7
    luv $v7[0], 0x1B0($1)
    vor $v20, $v6, $v31[0]
    vmulf $v6, $v4, $v5
    vadd $v3, $v6, $v6[1q]
    vadd $v6, $v3, $v6[2h]
    vmulf $v7, $v7, $v6[0h]
    bgtz $1, overlay_3_1748
     addi $1, $1, -0x20
    suv $v27[0], 0x0($7)
    andi $8, $3, 0x4
    sb $15, 0x3($7)
    sb $16, 0x7($7)
    lw $15, 0x0($7)
    beq $8, $0, 0x4001410
     lw $16, 0x4($7)
    andi $8, $3, 0x8
    lpv $v7[0], 0x90($29)
    ldv $v6[0], 0xA0($0)
    vmadn $v20, $v7, $v20[0h]
    beq $8, $0, overlay_3_17bc
     vmadm $v18, $v31, $v31[0]
    vmulf $v7, $v18, $v18
    vmulf $v7, $v7, $v18
    vmulf $v20, $v7, $v6[1]
    vmacf $v20, $v7, $v6[3]
    vmacf $v18, $v18, $v6[2]
overlay_3_17bc:
    j 0x04001410
     vadd $v18, $v18, $v31[4]
overlay_3_17c4:
    andi $1, $1, 0xFFF
    sw $1, 0x12C($0)
    jal 0x0400169C
     addi $8, $0, 0x3E0
    ori $8, $0, 0xDE0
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
overlay_3_1810:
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
    bgtz $1, overlay_3_1810
     addi $1, $1, -0x20
    j 0x04001688
     lh $31, 0xA0($0)
    nop

# DMA block 4, storage +0x13C0, 112 bytes.
.org 0x04001720
yield_overlay:
    j yield_overlay_1740
     nop
    nop
    jal 0x04001FC4
     ori $2, $0, 0x4000
    mtc0 $2, $c4
    break 0x0
    nop
yield_overlay_1740:
    ori $2, $0, 0x1000
    lw $6, 0xFD0($0)
    sw $28, 0xBE4($0)
    sw $27, 0xBE8($0)
    sw $26, 0xBEC($0)
    sw $23, 0xBF0($0)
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
