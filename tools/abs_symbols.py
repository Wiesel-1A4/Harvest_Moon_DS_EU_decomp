"""Absolute symbols that the original NitroSDK link defined in its linker script.

SDK code references a few linker-generated constants (stack sizes, arena starts, autoload table) as
`extern` symbols; in the ROM they are plain literal-pool words without a relocation. tools/lcf_keep.py
defines them in the linker script so C code can reference them by name, and tools/fmatch.py compares
a relocation to one of them with the original word by value.
"""

ABS_SYMBOLS = {
    "eur": {
        "SDK_AUTOLOAD_DTCM_START": 0x027E0000,  # DTCM base (the ROM relocates it to the dtcm module)
        "SDK_SYS_STACKSIZE": 0x00000000,
        "SDK_IRQ_STACKSIZE": 0x00000400,
        "SDK_MAIN_ARENA_LO": 0x022C2080,
        "SDK_SECTION_ARENA_EX_START": 0x023E0000,
        "SDK_SECTION_ARENA_ITCM_START": 0x01FF82E0,
        "SDK_SECTION_ARENA_DTCM_START": 0x027E0060,
        # middleware string "[SDK+NINTENDO:BACKUP]" (.version data inside crt0's BuildInfo block; the
        # ROM has no relocation for it). Not linker-defined, but at a fixed address before the data pass.
        "_SDK_NintendoBackup": 0x02000B9C,
    },
}

# Symbols the linker script itself computes (section bounds), with their value in the matching link.
# Code may reference them instead of a raw address so that a build whose code/data grew still works
# (shiftable builds); tools/fmatch.py compares such a relocation with the original word by value.
# lcf_keep.py does not define these (the lcf does).
LINKER_SYMBOLS = {
    "eur": {
        "ARM9_BSS_END": 0x022C2080,  # end of the static .bss (crt0 module params clear up to here)
    },
}
