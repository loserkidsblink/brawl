#pragma once

// The create and release routines walk these 16-byte entries up to the null name.
struct gfHeapCreateInfo {
    const char* m_name;
    int m_heapId;
    int m_memArena;
    int m_heapSize;
};

extern "C" void fn_800244C4(const gfHeapCreateInfo* infos);
extern "C" void fn_80024790(const gfHeapCreateInfo* infos);

extern gfHeapCreateInfo lbl_80421788[];
extern gfHeapCreateInfo lbl_80421890[];
extern gfHeapCreateInfo lbl_80421AD8[];
extern gfHeapCreateInfo lbl_80421CB8[];
extern gfHeapCreateInfo lbl_80421DB0[];
extern gfHeapCreateInfo lbl_80421E60[];
extern gfHeapCreateInfo lbl_80421E80[];
extern gfHeapCreateInfo lbl_80421F20[];
extern gfHeapCreateInfo lbl_80421FF0[];
extern gfHeapCreateInfo lbl_804220A0[];
extern gfHeapCreateInfo lbl_804220C0[];
extern gfHeapCreateInfo lbl_804220E0[];
extern gfHeapCreateInfo lbl_804221A0[];
extern gfHeapCreateInfo lbl_804221E8[];
extern gfHeapCreateInfo lbl_80422238[];
extern gfHeapCreateInfo lbl_80422288[];
extern gfHeapCreateInfo lbl_804222D8[];
extern gfHeapCreateInfo lbl_80422378[];
extern gfHeapCreateInfo lbl_804223B8[];
extern gfHeapCreateInfo lbl_80422498[];
