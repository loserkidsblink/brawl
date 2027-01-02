#include "revolution/ax.h"

// Mixer cycle counts used by AXSPB, as in revolution/AX/AXVPB.c.
// The compressor table, DSP image and vectors come from revolution/AX.
u32 __AXMixCycles[] = {2,   408,  408,  810,  1404, 1404, 1404, 1404,
                       408, 816,  816,  1218, 1812, 1812, 1812, 1812,
                       707, 1115, 1115, 1517, 2111, 2111, 2111, 2111,
                       707, 1115, 1115, 1517, 2111, 2111, 2111, 2111};

u32 __AXRmtMixCycles[] = {4, 86, 151, 151};
