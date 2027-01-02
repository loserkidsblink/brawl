#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

#define WN_PIKMIN_OWNER_INFO_CTOR
#define FT_PIKMIN_OWNER_INFO_DTOR
#include <so/templates/so_array_value_wnPikminPikminOwnerInfo.h>

// Shared by the array template instances here and the acCmdInterpreterStackData constructors.
extern const float lbl_27_rodata_2708;
extern const float lbl_27_rodata_270C;

inline wnPikminPikminOwnerInfo::wnPikminPikminOwnerInfo() {
    m_pos.m_x = lbl_27_rodata_2708;
    m_pos.m_y = lbl_27_rodata_2708;
    m_lr = lbl_27_rodata_270C;
    m_condition = -1;
    m_slot.m_index = 0;
}

typedef wnPikminPikminOwnerInfo VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 36);

// The size argument is ignored: the vector always starts empty (Fighter Pikmin passes a zero argument).
soArrayVector<VelaElm, 36>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<VelaElm, 36>::~soArrayVector() { }

// MATCH-ONLY: definitions follow the constructor so it loads these shared constants directly.
const float lbl_27_rodata_2708 = 0.0f;
const float lbl_27_rodata_270C = 1.0f;
