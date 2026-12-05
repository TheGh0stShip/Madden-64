.set noreorder
.set noat
.section .text
.balign 4
.globl rspbootTextStart
.globl rspbootTextEnd

/* Jump fields refer to the RSP IMEM bus, independently of RDRAM storage. */
.equ rsp_imem, 0x04001000
.equ load_text_pc, 0x04001008
.equ check_yield_pc, 0x0400103c
.equ load_task_pc, 0x04001064
.equ code_entry, 0x1080
.equ task_header, 0x0fc0
.equ task_flags, 4
.equ task_text, 0x10
.equ task_data, 0x18
.equ task_data_size, 0x1c
.equ task_wait_for_rdp, 2
.equ rsp_yield_requested, 0x80
.equ rsp_yielded_and_done, 0x5200
.equ rdp_dma_busy, 0x100

rspbootTextStart:
    j       load_task_pc
     addi   $1, $zero, task_header

load_text:
    lw      $2, task_text($1)
    addi    $3, $zero, 0x2000 - code_entry - 1
    addi    $7, $zero, code_entry
    mtc0    $7, $0
    mtc0    $2, $1
    mtc0    $3, $2
wait_text_dma:
    mfc0    $4, $6
    bne     $4, $zero, wait_text_dma
     nop
    jal     check_yield_pc
     nop
    jr      $7
     mtc0   $zero, $7

check_yield:
    mfc0    $8, $4
    andi    $8, $8, rsp_yield_requested
    bne     $8, $zero, yield_task
     nop
    jr      $ra
yield_task:
     mtc0   $zero, $7
    ori     $8, $zero, rsp_yielded_and_done
    mtc0    $8, $4
    break   0
    nop

load_task:
    lw      $2, task_flags($1)
    andi    $2, $2, task_wait_for_rdp
    beq     $2, $zero, load_data
     nop
    jal     check_yield_pc
     nop
    mfc0    $2, $11
    andi    $2, $2, rdp_dma_busy
    bgtz    $2, check_yield
     nop

load_data:
    lw      $2, task_data($1)
    lw      $3, task_data_size($1)
    addi    $3, $3, -1
wait_dma_slot:
    mfc0    $30, $5
    bne     $30, $zero, wait_dma_slot
     nop
    mtc0    $zero, $0
    mtc0    $2, $1
    mtc0    $3, $2
wait_data_dma:
    mfc0    $4, $6
    bne     $4, $zero, wait_data_dma
     nop
    jal     check_yield_pc
     nop
    j       load_text_pc
     nop
/* The SDK pads the IMEM transfer to a 16-byte boundary. */
.balign 16, 0
rspbootTextEnd:

.if rsp_imem + (load_task - rspbootTextStart) != load_task_pc
.error "RSP load_task placement changed"
.endif
.if rsp_imem + (load_text - rspbootTextStart) != load_text_pc
.error "RSP load_text placement changed"
.endif
.if rsp_imem + (check_yield - rspbootTextStart) != check_yield_pc
.error "RSP check_yield placement changed"
.endif
