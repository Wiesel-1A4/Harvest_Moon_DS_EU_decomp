"""Library (NitroSDK / NitroSystem / MSL / runtime) object assignment from docs/sdk_matches.tsv.

Each library function gets the object (source file) it was byte-matched against; functions matched
only by call graph / size get it from NAME_OBJ (SDK source layout) or from the preceding function.
Object names are canonicalised to the lower-case NitroSDK base name (ntr_sdk naming when available).

python tools/tu/libobjs.py   -> list library groups
"""
import csv
import re

import tulib

LIB_START = 0x021311E8   # first NitroSystem function (NNS_FND list); everything before is game code


def _objs(evidence):
    m = re.search(r"bytes==\(([^)]+)\)", evidence)
    if not m:
        m = re.search(r"fuzzy 0\.9\d vs (\S+)", evidence)   # near-identical match: same object
        return [m.group(1)] if m else []
    return [x.strip() for x in m.group(1).split(",") if "/" in x]


def _canon_map(rows):
    """pd_*-style object name (lower case) -> ntr_sdk name, learned from rows matching both."""
    cm = {}
    for r in rows:
        objs = _objs(r["evidence"])
        ntr = [o.split("/", 1)[1] for o in objs if o.startswith("ntr_")]
        for o in objs:
            if not o.startswith("ntr_") and ntr:
                cm[o.split("/", 1)[1].lower()] = ntr[0]
    return cm


def canon(objs, cm):
    if not objs:
        return None
    ntr = [o.split("/", 1)[1] for o in objs if o.startswith("ntr_")]
    if ntr:
        return ntr[0]
    base = objs[0].split("/", 1)[1]
    if base.lower() in cm:
        return cm[base.lower()]
    m = re.match(r"(OS|MI|SND|FS|CARD|PXI|GX|FX|CTRDG|SPI)_(.*)", base)
    if m:
        return m.group(1).lower() + "_" + m.group(2)
    if base.startswith("RTC_"):
        return base[4:]
    return base


def load_matches():
    rows = list(csv.DictReader(open(tulib.ROOT / "docs" / "sdk_matches.tsv"), delimiter="\t"))
    cm = _canon_map(rows)
    out = {}
    for r in rows:
        a = int(r["address"], 16)
        out[a] = dict(name=r["name"], lib=r["library"], obj=canon(_objs(r["evidence"]), cm),
                      conf=r["confidence"], ev=r["evidence"])
    return out, cm


# SDK function name -> source object, for library functions matched only by call graph / size
# (from the NitroSDK 3.0 / NitroSystem / MSL source layout). Values are canonical names.
NAME_OBJ = {
    "NNS_FndGetPrevListObject": "NNS_FND_list",
    "NNS_SndPlayerSetChannelPriority": "NNS_SND_player",
    "NNS_SndArcInitOnMemory": "NNS_SND_sndarc",
    "LoadWaveArc": "NNS_SND_sndarc_loader", "LoadBank": "NNS_SND_sndarc_loader",
    "LoadSeqArc": "NNS_SND_sndarc_loader", "LoadSeq": "NNS_SND_sndarc_loader",
    "NNS_SndArcLoadWaveArc": "NNS_SND_sndarc_loader",
    "FX_Div": "fx_cp",
    "GX_Init": "gx", "GX_DispOff": "gx", "GX_DispOn": "gx", "GX_SetGraphicsMode": "gx",
    "GX_ResetBankForSubOBJExtPltt": "gx_vramcnt",
    "GX_BeginLoadBGExtPltt": "gx_load2d", "GX_LoadBGExtPltt": "gx_load2d",
    "GX_BeginLoadOBJExtPltt": "gx_load2d", "GX_LoadOBJExtPltt": "gx_load2d",
    "GX_EndLoadOBJExtPltt": "gx_load2d",
    "OS_InitIrqTable": "os_irqTable",
    "OS_TryLockByWord": "os_spinLock", "OS_UnlockCartridge": "os_spinLock",
    "OS_TryLockCartridge": "os_spinLock", "OS_TryLockCard": "os_spinLock", "OS_UnlockCard": "os_spinLock",
    "OSi_GetUnusedThreadId": "os_thread", "OS_InitThread": "os_thread",
    "OSi_ExitThread_ArgSpecified": "os_thread", "OS_RescheduleThread": "os_thread",
    "OS_DisableScheduler": "os_thread", "OS_EnableScheduler": "os_thread",
    "OS_InitContext": "os_context",
    "OS_IsRunOnEmulator": "os_emulator", "OS_GetConsoleType": "os_emulator",
    "OS_EnableProtectionUnit": "os_protectionUnit", "OS_DisableProtectionUnit": "os_protectionUnit",
    "OS_SetProtectionRegion1": "os_protectionRegion", "OS_SetProtectionRegion2": "os_protectionRegion",
    "OS_InitException": "os_exception", "OSi_GetAndDisplayContext": "os_exception",
    "OS_EnableInterrupts": "os_system", "OS_DisableInterrupts": "os_system", "OS_SpinWait": "os_system",
    "OS_Terminate": "os_terminate_proc", "OS_Halt": "os_terminate_proc",
    "MI_SetWramBank": "mi_wram", "MI_SwapWord": "mi_swap",
    "SNDi_LockMutex": "snd_main", "SNDi_UnlockMutex": "snd_main",
    "SND_CommandInit": "snd_command", "SND_FlushCommand": "snd_command",
    "SND_CountFreeCommand": "snd_command", "SND_CountReservedCommand": "snd_command",
    "SND_DestroyBank": "snd_bank", "SND_GetNextInstData": "snd_bank",
    "PXI_Init": "pxi_init",
    "FSi_ReadTable": "fs_command_default", "FSi_OpenFileFastCommand": "fs_command_default",
    "FSi_SendCommand": "fs_archive",
    "PM_Init": "pm", "PM_PrependPreSleepCallback": "pm", "PM_AppendPostSleepCallback": "pm",
    "PM_DeletePreSleepCallback": "pm", "PM_DeletePostSleepCallback": "pm",
    "CARD_UnlockBackup": "card_backup", "CARDi_IdentifyBackupCore": "card_backup",
    "CARDi_RequestStreamCommandCore": "card_backup", "CARD_GetBackupSectorSize": "card_backup",
    "CARDi_TryReadCardDma": "card_rom", "CARDi_ReadRomIDCore": "card_rom",
    "CARDi_PulledOutCallback": "card_pullOut",
    "CTRDG_Init": "ctrdg_init",
    "__convert_from_newlines": "MSL_Common_buffer_io",
    "__dorounddecup": "MSL_fp_ansi",
    "_ll_udiv": "RUNTIME_ll_div", "_u32_div_f": "RUNTIME_s32_div_f",
}


def assign(db):
    ms, cm = load_matches()
    funcs = [it for it in db.items if it.kind == "function" and it.sec == ".text" and it.addr >= LIB_START]
    return [[f, (ms.get(f.addr) or {}).get("obj"), ms.get(f.addr)] for f in funcs]


def groups(db, min_unknown_run=4):
    """[(object, [functions...])] for the library region, in address order. A run of
    >= min_unknown_run functions without any match becomes its own 'unk_<addr>' object."""
    lst = assign(db)
    for row in lst:
        f, obj, m = row
        if obj is None and m is not None:
            row[1] = NAME_OBJ.get(m["name"])
    out = []
    prev = None
    i = 0
    while i < len(lst):
        f, obj, m = lst[i]
        if obj is None and m is None:
            j = i
            while j < len(lst) and lst[j][1] is None and lst[j][2] is None:
                j += 1
            if j - i >= min_unknown_run:
                out.append((f"unk_{f.addr:08x}", [x[0] for x in lst[i:j]]))
                prev = out[-1][0]
                i = j
                continue
        if obj is None:
            obj = prev
        if out and out[-1][0] == obj:
            out[-1][1].append(f)
        else:
            out.append((obj, [f]))
        prev = obj
        i += 1
    return out


# canonical object -> output path (libs/...)
def lib_path(obj):
    o = obj
    lo = o.lower()
    if lo.startswith("nns_"):
        mod = lo.split("_")[1]
        return f"libs/nitro_system/{mod}/{o}.c"
    if lo.startswith("msl_"):
        return f"libs/msl/{o}.c"
    if lo.startswith("unk_"):
        return f"libs/runtime/{o}.c"
    if lo.startswith("runtime_"):
        return f"libs/runtime/{o}.c"
    mods = {"os": "os", "mi": "mi", "gx": "gx", "g2": "gx", "fx": "fx", "snd": "snd", "fs": "fs",
            "card": "card", "pxi": "pxi", "ctrdg": "ctrdg", "tp": "spi", "pm": "spi", "external": "rtc",
            "convert": "rtc", "rtc": "rtc", "gxstate": "gx", "crt0": "init"}
    key = lo.split("_")[0]
    return f"libs/nitro/{mods.get(key, key)}/{o}.c"


if __name__ == "__main__":
    db = tulib.load()
    for obj, fs in groups(db):
        print(f"{fs[0].addr:08x}-{fs[-1].end:08x} {len(fs):3d} {obj:28s} {lib_path(obj)}")
