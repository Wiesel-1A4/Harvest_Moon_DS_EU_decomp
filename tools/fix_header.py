"""Restore the secure-area CRC in a ROM built by `dsd rom build`, then fix the header CRC.

The secure-area CRC (header 0x6C) is computed over the *encrypted* secure area, which
needs the ARM7 BIOS key table. We don't ship that, so when the built secure area is
byte-identical to the base ROM we copy the base ROM's CRC (the value the encryption would
produce). If the secure area differs, the field is left alone and a warning is printed;
emulators ignore it, only real hardware cares.

usage: python tools/fix_header.py <built.nds> <baserom.nds> <out.nds>
"""
import sys

SECURE_START, SECURE_END = 0x4000, 0x8000
SECURE_CRC_OFFSET = 0x6C
HEADER_CRC_OFFSET = 0x15E


def crc16(data: bytes, crc: int = 0xFFFF) -> int:
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def main() -> int:
    built_path, base_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
    with open(built_path, "rb") as f:
        rom = bytearray(f.read())
    with open(base_path, "rb") as f:
        base = f.read(SECURE_END)

    if rom[SECURE_START:SECURE_END] == base[SECURE_START:SECURE_END]:
        rom[SECURE_CRC_OFFSET:SECURE_CRC_OFFSET + 2] = base[SECURE_CRC_OFFSET:SECURE_CRC_OFFSET + 2]
    else:
        print("fix_header: secure area differs from base ROM, secure-area CRC not restored", file=sys.stderr)

    rom[HEADER_CRC_OFFSET:HEADER_CRC_OFFSET + 2] = crc16(rom[:HEADER_CRC_OFFSET]).to_bytes(2, "little")
    with open(out_path, "wb") as f:
        f.write(rom)
    return 0


if __name__ == "__main__":
    sys.exit(main())
