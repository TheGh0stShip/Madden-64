# Nintendo SDK graphics microcode 1.21, gspL3DEX_fifo.
# Source reconstruction from the archived SDK object. See docs/assembly-provenance.md.
# Blocks occur in RDRAM storage order. Each .org sets the DMA execution address.
# Register syntax follows the N64 Decomp Kit RSP assembler.

# DMA block 0, storage +0x0000, 3968 bytes.
.org 0x04001080
resident_imem:
    addi $29, $0, 0x110
    ori $2, $0, 0x2800
    mtc0 $2, $c4
    lqv $v31[0], 0x30($0)
    lqv $v30[0], 0x40($0)
    lw $4, 0xFC4($0)
    andi $4, $4, 0x1
    bne $4, $0, resident_imem_126c
     sw $0, 0xFC4($0)
    lw $23, 0x28($1)
    lw $3, 0x2C($1)
    sw $23, 0x40($29)
    sw $3, 0x44($29)
    mfc0 $4, $c11
    andi $4, $4, 0x1
    bne $4, $0, resident_imem_10e8
     mfc0 $4, $c9
    sub $23, $23, $4
    bgtz $23, resident_imem_10e8
     mfc0 $5, $c10
    beq $5, $0, resident_imem_10e8
     nop
    beq $5, $4, resident_imem_10e8
     nop
    j resident_imem_1104
     ori $3, $4, 0x0
resident_imem_10e8:
    mfc0 $4, $c11
    andi $4, $4, 0x400
    bne $4, $0, resident_imem_10e8
     addi $4, $0, 0x1
    mtc0 $4, $c11
    mtc0 $3, $c8
    mtc0 $3, $c9
resident_imem_1104:
    sw $3, 0x18($29)
    addi $23, $0, 0xCC0
    lw $5, 0x10($1)
    lw $2, 0x8($0)
    add $2, $2, $5
    sw $2, 0x8($0)
    jal resident_imem_11f0
     addi $30, $0, 0x8
    jal resident_imem_11cc
     lw $26, 0x30($1)
    lw $2, 0x20($1)
    lw $3, 0x24($1)
    sw $2, 0x20($29)
    sw $2, 0x24($29)
    add $2, $2, $3
    sw $2, 0x4C($29)
    lw $2, -0x8($0)
    sw $2, 0x108($0)
    jal resident_imem_1fc4
     addi $27, $0, 0x980
    lw $25, 0x0($27)
resident_imem_1158:
    lw $24, 0x4($27)
    srl $1, $25, 29
    andi $1, $1, 0x6
    addi $27, $27, 0x8
    bgtz $1, resident_imem_1184
     andi $18, $25, 0x3FF
    addi $22, $0, 0xAC0
    jal resident_imem_1210
     add $19, $24, $0
    jal resident_imem_1fd4
     add $20, $0, $22
resident_imem_1184:
    lh $2, 0xB8($1)
    jr $2
     srl $2, $25, 23
resident_imem_1190:
    mfc0 $2, $c4
    andi $2, $2, 0x80
    bne $2, $0, resident_imem_122c
     lh $21, 0x26($0)
resident_imem_11a0:
    bne $28, $27, resident_imem_1158
     lw $25, 0x0($27)
    j resident_imem_11cc
     lh $31, 0x104($0)
resident_imem_11b0:
    nop
    jal resident_imem_1fc4
     ori $2, $0, 0x4000
    mtc0 $2, $c4
    break 0x0
    nop
    addiu $0, $0, -0x4111
resident_imem_11cc:
    addi $28, $0, 0xAC0
    add $21, $0, $31
    addi $20, $0, 0x980
    add $19, $0, $26
    addi $26, $26, 0x140
    jal resident_imem_1fd4
     addi $18, $0, 0x13F
    jr $21
     addi $27, $0, 0x980
resident_imem_11f0:
    add $21, $0, $31
    lw $19, 0x0($30)
    lh $18, 0x4($30)
    jal resident_imem_1fd4
     lh $20, 0x6($30)
    jal resident_imem_1fc4
     nop
    jr $21
resident_imem_1210:
     srl $12, $19, 22
    andi $12, $12, 0x3C
    lw $12, 0x160($12)
    sll $19, $19, 8
    srl $19, $19, 8
    jr $31
     add $19, $19, $12
resident_imem_122c:
    ori $2, $0, 0x1000
    lw $6, 0xFD0($0)
    sw $28, 0xBC4($0)
    sw $27, 0xBC8($0)
    sw $26, 0xBCC($0)
    sw $23, 0xBD0($0)
    sw $6, 0xBFC($0)
    lw $19, 0x108($0)
    ori $20, $0, 0x0
    ori $18, $0, 0xBFF
    jal resident_imem_1fd8
     ori $17, $0, 0x1
    jal resident_imem_1fc4
     nop
    j resident_imem_11b0
     mtc0 $2, $c4
resident_imem_126c:
    jal resident_imem_11f0
     addi $30, $0, 0x8
    lw $23, 0xBD0($0)
    lw $28, 0xBC4($0)
    lw $27, 0xBC8($0)
    j resident_imem_1190
     lw $26, 0xBCC($0)
resident_imem_1288:
    add $21, $0, $31
    lw $19, 0x18($29)
    addi $18, $23, -0xCC0
    lw $23, 0x44($29)
    blez $18, resident_imem_1304
     add $20, $19, $18
    sub $20, $23, $20
    bgez $20, resident_imem_12c8
resident_imem_12a8:
     mfc0 $20, $c11
    andi $20, $20, 0x400
    bne $20, $0, resident_imem_12a8
resident_imem_12b4:
     mfc0 $23, $c10
    lw $19, 0x40($29)
    beq $23, $19, resident_imem_12b4
     nop
    mtc0 $19, $c8
resident_imem_12c8:
    mfc0 $23, $c10
    sub $20, $19, $23
    bgez $20, resident_imem_12e4
     add $20, $19, $18
    sub $20, $20, $23
    bgez $20, resident_imem_12c8
     nop
resident_imem_12e4:
    add $23, $19, $18
    addi $18, $18, -0x1
    addi $20, $0, 0xCC0
    jal resident_imem_1fd8
     addi $17, $0, 0x1
    jal resident_imem_1fc4
     sw $23, 0x18($29)
    mtc0 $23, $c9
resident_imem_1304:
    jr $21
     addi $23, $0, 0xCC0
    andi $2, $2, 0xFE
    lh $2, 0x76($2)
    jr $2
     lbu $1, -0x1($27)
    lbu $1, -0x3($27)
    lbu $2, -0x2($27)
    andi $3, $24, 0xFF
    lhu $1, 0x31E($1)
    lhu $2, 0x31E($2)
    addi $3, $3, 0x3
    sh $3, 0xF6($0)
    addi $25, $1, 0x0
    j resident_imem_1918
     lhu $31, 0xBA($0)
    lbu $1, -0x7($27)
    lbu $2, -0x6($27)
    addi $3, $0, 0x3
    lhu $1, 0x31E($1)
    sh $3, 0xF6($0)
    lhu $2, 0x31E($2)
    addi $25, $1, 0x0
    jal resident_imem_1918
     sh $2, 0xCBE($0)
    lbu $2, -0x5($27)
    lhu $1, 0xCBE($0)
    jal resident_imem_1918
     lhu $2, 0x31E($2)
    lbu $1, -0x5($27)
    addi $2, $25, 0x0
    jal resident_imem_1918
     lhu $1, 0x31E($1)
    lbu $1, -0x3($27)
    lbu $2, -0x2($27)
    addi $3, $0, 0x3
    sh $3, 0xF6($0)
    lhu $1, 0x31E($1)
    lhu $2, 0x31E($2)
    jal resident_imem_1918
     addi $25, $1, 0x0
    lbu $1, -0x2($27)
    andi $2, $24, 0xFF
    lhu $2, 0x31E($2)
    jal resident_imem_1918
     lhu $1, 0x31E($1)
    andi $2, $24, 0xFF
    lhu $2, 0x31E($2)
    addi $1, $25, 0x0
    j resident_imem_1918
     lhu $31, 0xBA($0)
    sbv $v31[6], 0x1C($29)
    lw $19, 0x24($29)
    lw $3, 0xFE0($0)
    addi $20, $0, 0x3C0
    sub $3, $3, $19
    bgez $3, resident_imem_1190
     addi $19, $19, -0x40
    jal resident_imem_1fd4
     addi $18, $0, 0x3F
    jal resident_imem_1fc4
     addi $3, $0, 0x440
    j resident_imem_17b8
     sw $19, 0x24($29)
    lbu $1, -0x5($27)
    lhu $2, -0x7($27)
    lh $5, 0x30E($1)
    add $5, $5, $2
    j resident_imem_1190
     sw $24, 0x0($5)
    sw $25, 0x10($29)
    sw $24, 0x14($29)
    lh $2, 0x6($29)
    andi $2, $2, 0xFFFD
    andi $3, $25, 0x1
    sll $3, $3, 1
    or $2, $2, $3
    j resident_imem_1190
     sh $2, 0x6($29)
    j resident_imem_144c
     addi $7, $29, 0x8
    addi $7, $29, 0xC
resident_imem_144c:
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
    j resident_imem_1574
     lw $24, 0xC($29)
    lhu $25, 0x31E($25)
    lhu $24, 0x31E($24)
    ori $2, $0, 0x7070
resident_imem_1490:
    lh $3, 0x24($25)
    and $2, $2, $3
    bne $25, $24, resident_imem_1490
     addi $25, $25, 0x28
    beq $2, $0, resident_imem_1190
     lb $2, 0x4A($29)
    addi $2, $2, -0x4
    bltz $2, resident_imem_11b0
     addi $3, $2, 0x378
    lw $26, 0x0($3)
    sb $2, 0x4A($29)
    j resident_imem_1190
     addi $28, $27, 0x0
    lhu $25, 0x31E($25)
    lw $25, 0x1C($25)
    sub $25, $25, $24
    bgtz $25, resident_imem_1190
     lw $24, -0x4($29)
    j resident_imem_1904
     lw $2, 0x4($29)
    or $2, $2, $24
    j resident_imem_1190
     sw $2, 0x4($29)
    lw $2, 0x4($29)
    nor $3, $24, $0
    and $2, $2, $3
    j resident_imem_1190
     sw $2, 0x4($29)
    lbu $2, -0x7($27)
    lhu $3, 0x31E($25)
    add $3, $3, $2
    j resident_imem_1190
     sw $24, 0x0($3)
    j resident_imem_11a0
     sw $24, -0x4($29)
    j resident_imem_1574
     lw $25, -0x4($29)
    srl $2, $25, 24
    ori $8, $0, 0xED
    bne $8, $2, resident_imem_1558
     andi $8, $25, 0xFFF
    sh $8, 0x36($29)
    srl $8, $25, 12
    andi $8, $8, 0xFFF
    sh $8, 0x34($29)
    andi $8, $24, 0xFFF
    sh $8, 0x3A($29)
    srl $8, $24, 12
    andi $8, $8, 0xFFF
    sh $8, 0x38($29)
resident_imem_1558:
    sra $2, $25, 24
    addi $2, $2, 0x3
    bltz $2, resident_imem_1574
     addi $2, $2, 0x18
    jal resident_imem_1210
     add $19, $24, $0
    add $24, $19, $0
resident_imem_1574:
    sw $25, 0x0($23)
    sw $24, 0x4($23)
    jal resident_imem_1288
     addi $23, $23, 0x8
    bgtz $2, resident_imem_1190
     nop
    j resident_imem_11a0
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
    jal resident_imem_185c
     lhu $7, 0x31E($1)
    llv $v17[0], 0x14($29)
    jal resident_imem_1884
     llv $v17[8], 0x14($29)
resident_imem_15d4:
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
    addi $22, $22, 0x20
    vmudm $v18, $v18, $v17
resident_imem_1610:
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
    beq $12, $0, resident_imem_1704
     vlt $v6, $v6, $v29[0q]
    lqv $v3[0], 0x370($0)
    vmudn $v5, $v5, $v3[0]
    vmadh $v4, $v4, $v3[0]
    vadd $v4, $v4, $v3[1]
    vge $v4, $v4, $v31[0]
    vlt $v4, $v4, $v3[2]
    sbv $v4[5], 0x13($7)
    sw $16, 0x18($7)
    sbv $v4[13], 0x1B($7)
    lw $16, 0x18($7)
resident_imem_1704:
    slv $v18[0], 0x14($7)
    sdv $v6[0], 0x18($7)
    ssv $v7[4], 0x1E($7)
    ssv $v27[6], 0x20($7)
    bltz $9, resident_imem_1748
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
    bgtz $9, resident_imem_15d4
resident_imem_1748:
     lh $8, 0x106($0)
    jr $8
     andi $8, $1, 0x1
    sbv $v31[6], 0x1C($29)
    bne $8, $0, resident_imem_17c8
     andi $7, $1, 0x2
    addi $20, $0, 0x3C0
    andi $8, $1, 0x4
    beq $8, $0, resident_imem_1794
     lqv $v26[0], 0x30($22)
    lw $19, 0x24($29)
    lw $8, 0x4C($29)
    addi $17, $0, 0x1
    addi $1, $19, 0x40
    beq $19, $8, resident_imem_1794
     addi $12, $0, 0x3F
    jal resident_imem_1fd8
     sw $1, 0x24($29)
    jal resident_imem_1fc4
resident_imem_1794:
     lqv $v28[0], 0x10($22)
    beq $7, $0, resident_imem_17d4
     lqv $v27[0], 0x20($22)
    sqv $v26[0], 0x30($20)
    lqv $v29[0], 0x0($22)
    sqv $v28[0], 0x10($20)
resident_imem_17ac:
    addi $3, $0, 0x440
    sqv $v27[0], 0x20($20)
    sqv $v29[0], 0x0($20)
resident_imem_17b8:
    addi $1, $0, 0x3C0
    addi $2, $0, 0x400
    j resident_imem_17f8
     lh $31, 0xBA($0)
resident_imem_17c8:
    lqv $v26[0], 0x30($22)
    j resident_imem_1794
     addi $20, $0, 0x400
resident_imem_17d4:
    addiu $3, $0, 0xDE0
    addu $1, $0, $22
    jal resident_imem_17f8
     addu $2, $0, $20
    sqv $v6[0], 0x30($20)
    sqv $v5[0], 0x10($20)
    lqv $v27[0], 0x0($3)
    j resident_imem_17ac
     lqv $v29[0], -0x20($3)
resident_imem_17f8:
    addi $19, $3, 0x10
resident_imem_17fc:
    vmudh $v5, $v31, $v31[0]
    addi $18, $1, 0x8
resident_imem_1804:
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
    bne $1, $18, resident_imem_1804
     vmadn $v6, $v31, $v31[0]
    addi $2, $2, -0x20
    addi $1, $1, 0x8
    sqv $v5[0], 0x0($3)
    sqv $v6[0], 0x20($3)
    bne $3, $19, resident_imem_17fc
     addi $3, $3, 0x10
    jr $31
     nop
resident_imem_185c:
    addi $8, $0, 0x360
    lqv $v3[0], 0x50($0)
    lsv $v19[0], 0x2($29)
    lh $3, 0x4($29)
    ldv $v0[0], 0x0($8)
    ldv $v1[0], 0x8($8)
    ldv $v0[8], 0x0($8)
    ldv $v1[8], 0x8($8)
    jr $31
     vmudh $v0, $v0, $v3
resident_imem_1884:
    addi $8, $0, 0x440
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
    j resident_imem_1190
     sqv $v0[0], 0x0($5)
    bgtz $1, resident_imem_1904
     lb $2, 0x4A($29)
    addi $4, $2, -0x44
    bgtz $4, resident_imem_1190
     addi $3, $2, 0x378
    addi $2, $2, 0x4
    add $26, $26, $27
    sub $26, $26, $28
    sw $26, 0x0($3)
    sb $2, 0x4A($29)
resident_imem_1904:
    jal resident_imem_1210
     add $19, $24, $0
    add $26, $19, $0
    j resident_imem_1190
     addi $28, $27, 0x0
resident_imem_1918:
    sw $31, 0x1F0($0)
    addi $7, $0, 0xDB8
    lh $8, 0x102($0)
    sh $8, 0x106($0)
    lh $19, 0x24($1)
    lh $17, 0x24($2)
    or $5, $19, $17
    beq $5, $0, resident_imem_1ab0
     and $6, $19, $17
    beq $6, $0, resident_imem_1948
     nop
    jr $31
resident_imem_1948:
     addi $6, $0, 0xC
resident_imem_194c:
    beq $6, $0, resident_imem_1ab0
     addi $6, $6, -0x2
    lh $19, 0x24($1)
    lh $17, 0x24($2)
    lh $14, 0xA8($6)
    and $12, $19, $14
    and $13, $17, $14
    or $5, $12, $13
    beq $5, $0, resident_imem_194c
     nop
    addi $7, $7, 0x28
    beq $12, $0, resident_imem_198c
     add $20, $1, $0
    add $10, $2, $0
    j resident_imem_1998
     add $1, $7, $0
resident_imem_198c:
    add $10, $1, $0
    add $20, $2, $0
    add $2, $7, $0
resident_imem_1998:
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
    bgez $8, resident_imem_1a00
     vmadh $v7, $v7, $v31[2]
    vmudn $v3, $v3, $v31[3]
    vmadh $v7, $v7, $v31[3]
resident_imem_1a00:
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
    jal resident_imem_185c
     lw $15, 0x0($7)
    j resident_imem_1610
     ori $9, $0, 0x1
    nop
resident_imem_1ab0:
    lb $5, 0x7($29)
    ori $5, $5, 0xC8
    vxor $v0, $v0, $v0
    lh $3, 0x1A($1)
    lh $17, 0x1A($2)
    slt $7, $17, $3
    blez $7, resident_imem_1ae4
     addi $7, $3, 0x0
    addi $3, $17, 0x0
    addi $17, $7, 0x0
    addi $7, $1, 0x0
    addi $1, $2, 0x0
    addi $2, $7, 0x0
resident_imem_1ae4:
    lh $8, 0x18($1)
    lh $9, 0x18($2)
    andi $18, $5, 0x7
    blez $18, resident_imem_1b4c
     luv $v4[0], 0x10($1)
    lw $7, 0x4($29)
    andi $7, $7, 0x200
    bgtz $7, resident_imem_1b10
     luv $v22[0], 0x10($2)
    luv $v4[0], 0x10($25)
    luv $v22[0], 0x10($25)
resident_imem_1b10:
    vadd $v5, $v0, $v0
    vadd $v23, $v0, $v0
    vmudm $v4, $v4, $v31[7]
    vmudm $v22, $v22, $v31[7]
    lsv $v4[8], 0x1C($1)
    lsv $v22[8], 0x1C($2)
    lsv $v5[8], 0x1E($1)
    lsv $v23[8], 0x1E($2)
    llv $v4[10], 0x14($1)
    llv $v22[10], 0x14($2)
    vsubc $v24, $v23, $v5
    vsub $v6, $v22, $v4
    vmudl $v24, $v24, $v30[2]
    vmadm $v6, $v6, $v30[2]
    vmadn $v24, $v31, $v31[0]
resident_imem_1b4c:
    lh $1, 0x34($29)
    lh $2, 0x38($29)
    sub $11, $17, $3
    sub $10, $9, $8
    mtc2 $11, $v1[0]
    mtc2 $10, $v2[0]
    vmov $v3[e8], $v31[0]
    vrcp $v21[e8], $v2[0]
    vrcph $v20[e8], $v31[0]
    beq $11, $0, resident_imem_1c6c
     vrcp $v9[e8], $v1[0]
    vrcph $v8[e8], $v31[0]
    vmudl $v3, $v3, $v31[2]
    vmadm $v2, $v2, $v31[2]
    vmadn $v3, $v31, $v31[0]
    vmudl $v11, $v9, $v3[0]
    vmadm $v11, $v8, $v3[0]
    vmadn $v11, $v9, $v2[0]
    vmadh $v10, $v8, $v2[0]
    vand $v11, $v11, $v30[1]
    blez $18, resident_imem_1bb0
     vmudl $v27, $v24, $v9[0]
    vmadm $v27, $v6, $v9[0]
    vmadn $v27, $v24, $v8[0]
    vmadh $v26, $v6, $v8[0]
resident_imem_1bb0:
    mfc2 $4, $v10[0]
    sra $7, $4, 31
    xor $4, $7, $4
    andi $7, $7, 0x1
    add $4, $4, $7
    mfc2 $7, $v30[12]
    slt $4, $4, $7
    bgtz $4, resident_imem_1bd8
     nop
    xor $11, $11, $11
resident_imem_1bd8:
    bgtz $10, resident_imem_1bec
     add $7, $11, $10
    bgez $7, resident_imem_1bf8
     nop
    j resident_imem_1c6c
resident_imem_1bec:
     sub $7, $11, $10
    bltz $7, resident_imem_1c6c
     nop
resident_imem_1bf8:
    addi $7, $0, 0x0
    sb $7, 0xDE2($0)
    lh $21, 0xF6($0)
    sub $12, $8, $21
    add $13, $8, $21
    mtc2 $12, $v14[0]
    vmov $v15[e8], $v31[0]
    mtc2 $13, $v16[0]
    vmov $v17[e8], $v31[0]
    vmudl $v15, $v15, $v31[4]
    vmadm $v14, $v14, $v31[4]
    vmadn $v15, $v31, $v31[0]
    vmudl $v17, $v17, $v31[4]
    vmadm $v16, $v16, $v31[4]
    vmadn $v17, $v31, $v31[0]
    jal resident_imem_1f08
     addi $7, $3, 0x0
    addi $6, $0, 0x80
    addi $16, $17, 0x0
    addi $15, $17, 0x0
    addi $14, $3, 0x0
    blez $18, resident_imem_1c64
     vadd $v12, $v0, $v10
    vxor $v2, $v2, $v2
    vxor $v3, $v3, $v3
    vadd $v28, $v0, $v26
    vadd $v29, $v0, $v27
resident_imem_1c64:
    j resident_imem_1db0
     vadd $v13, $v0, $v11
resident_imem_1c6c:
    addi $7, $0, 0x1
    sb $7, 0xDE2($0)
    blez $18, resident_imem_1c88
     vmudl $v3, $v24, $v21[0]
    vmadm $v3, $v6, $v21[0]
    vmadn $v3, $v24, $v20[0]
    vmadh $v2, $v6, $v20[0]
resident_imem_1c88:
    slt $7, $9, $8
    blez $7, resident_imem_1ca4
     sb $18, 0xDE0($0)
    add $4, $0, $9
    add $18, $0, $8
    j resident_imem_1cac
     nop
resident_imem_1ca4:
    add $4, $0, $8
    add $18, $0, $9
resident_imem_1cac:
    sub $19, $1, $4
    sra $20, $19, 31
    and $19, $20, $19
    sub $1, $1, $19
    sub $19, $2, $18
    sra $20, $19, 31
    and $19, $20, $19
    add $2, $18, $19
    slt $7, $9, $8
    blez $7, resident_imem_1ce0
     addi $6, $0, 0x80
    j resident_imem_1ce4
     nop
resident_imem_1ce0:
    addi $6, $0, 0x0
resident_imem_1ce4:
    lb $18, 0xDE0($0)
    bgtz $11, resident_imem_1d50
     nop
    blez $18, resident_imem_1d10
     vadd $v4, $v0, $v22
    vxor $v27, $v27, $v27
    vxor $v26, $v26, $v26
    vxor $v10, $v10, $v10
    vxor $v11, $v11, $v11
    vxor $v12, $v12, $v12
    vxor $v13, $v13, $v13
resident_imem_1d10:
    mtc2 $9, $v14[0]
    vmov $v15[e8], $v31[0]
    mtc2 $8, $v16[0]
    vmov $v17[e8], $v31[0]
    vmudl $v15, $v15, $v31[4]
    vmadm $v14, $v14, $v31[4]
    vmadn $v15, $v31, $v31[0]
    vmudl $v17, $v17, $v31[4]
    vmadm $v16, $v16, $v31[4]
    vmadn $v17, $v31, $v31[0]
    lh $21, 0xF6($0)
    add $16, $17, $21
    add $15, $17, $21
    sub $14, $17, $21
    j resident_imem_1da4
     nop
resident_imem_1d50:
    mtc2 $8, $v14[0]
    vmov $v15[e8], $v31[0]
    vmudl $v15, $v15, $v31[4]
    vmadm $v14, $v14, $v31[4]
    vmadn $v15, $v31, $v31[0]
    vmov $v16[e8], $v14[0]
    vmov $v17[e8], $v15[0]
    lh $21, 0xF6($0)
    sub $14, $3, $21
    add $15, $3, $21
    add $16, $17, $21
    jal resident_imem_1f08
     addi $7, $14, 0x0
    vxor $v12, $v12, $v12
    vxor $v13, $v13, $v13
    addi $23, $23, 0x8
    ssv $v16[0], 0x8($23)
    ssv $v17[0], 0xA($23)
    ssv $v10[0], 0xC($23)
    ssv $v11[0], 0xE($23)
    addi $23, $23, -0x8
resident_imem_1da4:
    nop
    vxor $v28, $v28, $v28
    vxor $v29, $v29, $v29
resident_imem_1db0:
    addi $7, $0, 0xED
    sb $7, 0x0($23)
    lh $7, 0x36($29)
    sll $1, $1, 20
    sll $7, $7, 8
    or $1, $1, $7
    lh $7, 0x3A($29)
    sll $2, $2, 12
    or $2, $2, $7
    sw $1, 0x1($23)
    sw $2, 0x4($23)
    addi $23, $23, 0x8
    sb $5, 0x0($23)
    sb $6, 0x1($23)
    sh $16, 0x2($23)
    sh $15, 0x4($23)
    sh $14, 0x6($23)
    ssv $v14[0], 0x10($23)
    ssv $v15[0], 0x12($23)
    ssv $v10[0], 0x14($23)
    ssv $v11[0], 0x16($23)
    ssv $v16[0], 0x18($23)
    ssv $v17[0], 0x1A($23)
    ssv $v12[0], 0x1C($23)
    ssv $v13[0], 0x1E($23)
    andi $7, $5, 0x4
    blez $7, resident_imem_1e44
     addi $23, $23, 0x20
    sdv $v4[0], 0x0($23)
    sdv $v2[0], 0x8($23)
    sdv $v0[0], 0x10($23)
    sdv $v3[0], 0x18($23)
    sdv $v28[0], 0x28($23)
    sdv $v29[0], 0x38($23)
    sdv $v26[0], 0x20($23)
    sdv $v27[0], 0x30($23)
    addi $23, $23, 0x40
resident_imem_1e44:
    andi $7, $5, 0x2
    blez $7, resident_imem_1e98
     nop
    slv $v4[10], 0x0($23)
    ssv $v31[1], 0x4($23)
    ssv $v31[0], 0x6($23)
    slv $v2[10], 0x8($23)
    slv $v0[0], 0xC($23)
    slv $v5[10], 0x10($23)
    slv $v0[0], 0x14($23)
    slv $v3[10], 0x18($23)
    slv $v0[0], 0x1C($23)
    slv $v26[10], 0x20($23)
    slv $v0[0], 0x24($23)
    slv $v28[10], 0x28($23)
    slv $v0[0], 0x2C($23)
    slv $v27[10], 0x30($23)
    slv $v0[0], 0x34($23)
    slv $v29[10], 0x38($23)
    slv $v0[0], 0x3C($23)
    addi $23, $23, 0x40
resident_imem_1e98:
    andi $7, $5, 0x1
    blez $7, resident_imem_1ef8
     nop
    vmudn $v5, $v5, $v30[4]
    vmadh $v4, $v4, $v30[4]
    vmadn $v5, $v31, $v31[0]
    vmudn $v3, $v3, $v30[4]
    vmadh $v2, $v2, $v30[4]
    vmadn $v3, $v31, $v31[0]
    vmudn $v27, $v27, $v30[4]
    vmadh $v26, $v26, $v30[4]
    vmadn $v27, $v31, $v31[0]
    vmudn $v29, $v29, $v30[4]
    vmadh $v28, $v28, $v30[4]
    vmadn $v29, $v31, $v31[0]
    ssv $v4[8], 0x0($23)
    ssv $v5[8], 0x2($23)
    ssv $v2[8], 0x4($23)
    ssv $v3[8], 0x6($23)
    ssv $v26[8], 0x8($23)
    ssv $v27[8], 0xA($23)
    ssv $v28[8], 0xC($23)
    ssv $v29[8], 0xE($23)
    addi $23, $23, 0x10
resident_imem_1ef8:
    jal resident_imem_1288
     lw $31, 0x1F0($0)
    jr $31
     nop
resident_imem_1f08:
    sll $7, $7, 14
    mtc2 $7, $v1[0]
    vmudl $v18, $v11, $v1[0]
    vmadm $v19, $v10, $v1[0]
    vmadn $v18, $v31, $v31[0]
    vsubc $v15, $v15, $v18
    lb $7, 0xDE2($0)
    bgtz $7, resident_imem_1f34
     vsub $v14, $v14, $v19
    vsubc $v17, $v17, $v18
    vsub $v16, $v16, $v19
resident_imem_1f34:
    blez $18, resident_imem_1f50
     nop
    vmudl $v18, $v27, $v1[0]
    vmadm $v19, $v26, $v1[0]
    vmadn $v18, $v31, $v31[0]
    vsubc $v5, $v5, $v18
    vsub $v4, $v4, $v19
resident_imem_1f50:
    jr $31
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

# DMA block 1, storage +0x0F80, 112 bytes.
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
    nop
    nop
    nop
    nop
    nop
    nop
