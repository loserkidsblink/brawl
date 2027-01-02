#include <types.h>

// HYPOTHESIS: two (value, flag) pairs initialized in the static initializer (the owner of the pairs is not known).
struct stOperatorDebugIntrusionPair {
    u32 m_0;
    u32 m_4;
    stOperatorDebugIntrusionPair(u32 first, u32 second) : m_0(first), m_4(second) { }
};
static stOperatorDebugIntrusionPair g_stOperatorDebugIntrusionPairA(0xff, 0);
static stOperatorDebugIntrusionPair g_stOperatorDebugIntrusionPairB(0xff, 1);

// Placeholder translation-unit functions (names come from the module map; bodies match the target assembly).
extern "C" {

} // extern "C"

// TODO: clean up, give variables real names
namespace jj_2544DC {
typedef unsigned char u8;

extern "C" float randf__Fv();
static const float s_intrusionTiming[4] = {0.0f, 1200.0f, 20.0f, 60.0f};

struct SoWork {
    char pad[0x40];
    u8 unk40;
    char pad2[0xb];
    float unk4C;
    float unk50;
};

extern "C" void fn_27_2544DC(SoWork* self) {
    float* c = (float*)s_intrusionTiming;
    self->unk40 = 1;
    self->unk4C = c[1] + c[2] * (c[3] * randf__Fv());
    self->unk50 = c[1] + c[2] * (c[3] * randf__Fv());
}
}

