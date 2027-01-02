#include <cm/cm_stage_param.h>

cmStageParamPausedOffsetRange::cmStageParamPausedOffsetRange() :
    m_0(-70.0f), m_4(70.0f), m_8(30.0f), m_12(1.0f) { }

// Default camera parameters copied by CameraController at construction.
// The pause table has 20 entries. The controller reads the first 19.
extern "C" {
f32 g_defaultStageCamera[16] = {
    -70.0f, 70.0f, 50.0f, 0.0f,
    85.0f, 900.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.78f, 0.0f, 0.0f, 0.0f,
};
f32 g_defaultPauseCamera[20] = {
    60.0f, 40.0f, 100.0f, 200.0f,
    18.0f, 45.0f, 72.0f, 72.0f,
};
f32 g_defaultFixedCamera[6] = { -8.0f, 159.0f, 424.0f, 25.0f, -6.0f, 0.0f };
}
