OUTPUT_ARCH("riscv")
ENTRY(_start)

PAGE_SIZE       = 4096;
_PROGRAM_START   = 0x81000000;
_TRAP_START      = 0x82000000;

SECTIONS
{
    . = _PROGRAM_START;
    .text : {
        *(.text.init.header)
        *(.text.init)
        *(.text)
        *(.text.*)
    }

    . = ALIGN(PAGE_SIZE);

    .data : {
        PROVIDE(SECTION_INIT_DATA_START = .);
        *(.data.init.readonly)
        . = ALIGN(PAGE_SIZE);
        PROVIDE(SECTION_INIT_DATA_END = .);
        *(.data.percpu.*)
        . = ALIGN(PAGE_SIZE);
        *(.data)
        *(.data.*)
        . = . + PAGE_SIZE * 16;
        . = ALIGN(PAGE_SIZE);
        *(.data.init_stack)
        PROVIDE(INIT_TASK_SP = .);
    }

    . = ALIGN(PAGE_SIZE);
    .bss : {
        PROVIDE(SECTION_BSS_START = .);
        *(.bss)
        PROVIDE(SECTION_BSS_END = .);
    }


    . = _TRAP_START;
    . = ALIGN(PAGE_SIZE);
    .trap : {
        PROVIDE(SECTION_TRAP_STACK_START = .);
        *(.trap.stack)
        . = ALIGN(4096);
        PROVIDE(SECTION_TRAP_TEXT_START = .);
        *(.trap.text)
    }
}