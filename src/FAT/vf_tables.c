#include <types.h>
#include <FAT/fat_vf.h>

// HYPOTHESIS: grouped here for the combined FAT unit. The repeated delimiters
// have distinct addresses in the directory, entry and path routines.

// File name classification and the reserved entries for FAT12, FAT16 and FAT32.
const u8 lbl_80416950[96] = {
    1, 3, 0, 3, 3, 3, 3, 3, 3, 3, 0, 1, 1, 3, 3, 0,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 1, 0, 1, 0, 0,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 1, 0, 1, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 3, 3, 0,
};
const PF_FAT_VALUES lbl_804169B0[3] = {
    { 0xff7, 0xff8, 0xfff, 0xf00, 0xfff },
    { 0xfff7, 0xfff8, 0xffff, 0xff00, 0xffff },
    { 0xffffff7, 0xffffff8, 0xfffffff, 0xfffff00, 0xfffffff },
};

// The default volume label and the PrFile2 error conversion table.
u8 lbl_80492720[12] = "NO NAME    ";
s32 lbl_80492730[40] __attribute__((aligned(8))) = {
    0, 22, 22, 2, 16, 90, 28, 8, 17, 8,
    22, 13, 88, 8, 8, 8, 13, 5, 8, 13,
    2, 23, 24, 21, 13, 1, 8, 8, 8, 8,
    12, 22, 22, 8, 2, 8, 8, 27, 9, 46,
};

s32 VFSysCheckExistPrfFile_nandflash(struct VF_HANDLE_DEVICE*, const s8*, void*, u32);
s32 VFSysCheckExistPrfFile_ram(struct VF_HANDLE_DEVICE*, const s8*, void*, u32);
s32 VFSysCheckExistPrfFile_dvd(struct VF_HANDLE_DEVICE*, const s8*, void*, u32);
VFSysCheckExistPrfFileFunc lbl_804927D0[4] = {
    VFSysCheckExistPrfFile_nandflash, VFSysCheckExistPrfFile_ram, VFSysCheckExistPrfFile_dvd, NULL
};

#pragma section ".sdata" ".sdata"
// Keep the empty strings in initialized data along with the other delimiters.
s8 lbl_8059FE28[2] __attribute__((aligned(4))) = "\\";
s8 lbl_8059FE2C[2] __attribute__((aligned(4))) = "/";
__declspec(section ".sdata") s8 lbl_8059FE30[4] __attribute__((aligned(4))) = "";
s8 lbl_8059FE34[2] __attribute__((aligned(4))) = ":";
s8 lbl_8059FE38[4] __attribute__((aligned(4))) = "..\\";
s8 lbl_8059FE3C[4] __attribute__((aligned(4))) = "../";
s8 lbl_8059FE40[3] __attribute__((aligned(4))) = "..";
s8 lbl_8059FE44[3] __attribute__((aligned(4))) = ".\\";
s8 lbl_8059FE48[2] __attribute__((aligned(4))) = ".";
s8 lbl_8059FE4C[2] __attribute__((aligned(4))) = ":";
s8 lbl_8059FE50[2] __attribute__((aligned(4))) = "\\";
s8 lbl_8059FE54[2] __attribute__((aligned(4))) = "/";
__declspec(section ".sdata") s8 lbl_8059FE58[8] __attribute__((aligned(4))) = "";
s8 lbl_8059FE60[2] __attribute__((aligned(4))) = ":";
__declspec(section ".sdata") s8 lbl_8059FE64[4] __attribute__((aligned(4))) = "";
s8 lbl_8059FE68[2] __attribute__((aligned(4))) = ".";
s8 lbl_8059FE6C[3] __attribute__((aligned(4))) = "..";
s8 lbl_8059FE70[3] __attribute__((aligned(4))) = "*.";
s8 lbl_8059FE74[2] __attribute__((aligned(4))) = "\\";
s8 lbl_8059FE78[2] __attribute__((aligned(4))) = "/";
s8 lbl_8059FE7C[2] __attribute__((aligned(4))) = "*";
s8 lbl_8059FE80[2] __attribute__((aligned(4))) = "?";
s8 lbl_8059FE84[4] __attribute__((aligned(4))) = "*.*";
s8 lbl_8059FE88 = 1;
s8 lbl_8059FE89 = 2;
s8 lbl_8059FE8C[2] __attribute__((aligned(4))) = " ";
PDM_INIT_DISK lbl_8059FE90 = { VFi_nanddrv_init_drv_tbl, 0 };

// The short-name signature occurs once per group of path routines.
__declspec(section ".sdata2") s8 lbl_805A49D8 __attribute__((aligned(8))) = 1;
__declspec(section ".sdata2") s8 lbl_805A49D9 = 2;
const s8 lbl_805A49DC __attribute__((aligned(4))) = 1;
const s8 lbl_805A49DD = 2;
const s8 lbl_805A49E0 __attribute__((aligned(4))) = 1;
const s8 lbl_805A49E1 = 2;
