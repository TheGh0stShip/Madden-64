.set noreorder
.set noat
.text

.equ stack_top, 0x803FFFF0
.equ bss_start, 0x800776C0
.equ bss_end, 0x8008B8E0

.globl program_entry
.ent program_entry
program_entry:
    lui     $sp, stack_top >> 16
    ori     $sp, $sp, stack_top & 0xFFFF
    lui     $t0, %hi(bss_start)
    addiu   $t0, $t0, %lo(bss_start)
    lui     $t1, %hi(bss_end)
    addiu   $t1, $t1, %lo(bss_end)
    beq     $t0, $t1, start_game
     nop
clear_bss:
    addiu   $t0, $t0, 4
    sltu    $at, $t0, $t1
    bne     $at, $zero, clear_bss
     sw     $zero, -4($t0)
start_game:
    jal     func_8002E6C8
     nop
    break   1, 2                   # SNMAIN safety trap code 0x402
.end program_entry
