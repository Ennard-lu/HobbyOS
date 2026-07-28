.global _start
.global SECTION_BSS_START
.global SECTION_BSS_END

.global INIT_TASK_SP
.global start_kernel

.section .text.init.header
_start:
    call    bss_clear
    la      sp, INIT_TASK_SP
    call    start_kernel

spin:
    j   spin

bss_clear:
    la      t0, SECTION_BSS_START
    la      t1, SECTION_BSS_END
    bge     t0, t1, out
loop:
    sd      zero, 0(t0)
    addi    t0, t0, 8
    blt     t0, t1, loop
out:
    ret
