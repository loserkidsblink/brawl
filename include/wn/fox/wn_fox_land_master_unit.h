#pragma once

// Keep the same Landmaster builder and observer types in the lifecycle, thunk, and event code.
#define FT_POKETRAINER_KINETIC_ENERGY_DTOR_INLINE // BYTES: the builder destructors expand the kinetic energy destructors
#define WN_FOX_LAND_MASTER_TRANSACTOR_OUTLINE // BYTES: the kinetic builder calls the transactor constructor
#define SO_EVENT_OBSERVER_DTOR_INLINE // BYTES: the builder destructors expand the observer bases (they deregister from the event manager)
#define WN_EVENT_UNIT_NULL_CTOR_OWNER // BYTES: the disabled event units are built and destroyed out of line
#define SO_EVENT_UNIT_NULL_OUTLINE_DTOR // BYTES: see above
#define SO_ARTICLE_EVENT_OBSERVER_FULL // MATCH-ONLY: the builder constructor expands the full observer list constructor
#define WN_FOX_LAND_MASTER_EFSCREEN // MATCH-ONLY: the effect module builder inlines the efScreenHandle constructor
#define WN_KINETIC_GRAVITY_INLINE_DTOR
#define SO_STATUS_KINETIC_SLOT
#define WN_FOX_LAND_MASTER_SHELL_FULL
#define FT_MODULE_BUILDER
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the article destructor expands the empty soParamAccesser base destructor
#define WN_FOX_LAND_MASTER_UNIT
#define SO_DAMAGE_OBSERVER_GENERIC_BASE // BYTES: the constructor expands the damage observer base
#define WN_ANIMCMD_UNIT5_SELECT
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define WN_INSIDE_EVENT_NULL_TAIL
#define SO_SHAKE_TERM_CTOR
#define SO_EFFECT_CONTINUAL_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define WN_TRANSITION_CTOR_INLINE
#define WN_TRANSITION_INFO_BARE
#define WN_ATTACK_ABSOLUTE_DTOR_INLINE
#define SO_NULLABLE_INLINE_CTOR
#define SO_NULLABLE_INTERFACE_BASE // BYTES: the constructor shows the soNullableInterface level under soNullable
#define WN_ANIMCMD_UNIT_CTOR_OUTLINE
#define WN_ANIMCMD_UNIT_FLOAT_ARG
#define WN_ANIMCMD_STACK_PTR
#define WN_ACCESSER_CTOR_INLINE
#include <wn/wn_module_accesser_builder.h>
#include <wn/fox/wn_fox_blaster.h>
#include <wn/fox/wn_fox_land_master.h>
#include <wn/fox/wn_fox_land_master_status_uniq_process_common.h>
#include <wn/wn_extend_param_accesser.h>
#include <so/so_module_accesser.h>
#include <so/link/so_link_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/stop/so_stop_module_impl.h>
#include <so/damage/so_damage.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/so_value_accesser.h>
#include <so/so_module_hyp.h>
#include <mt/mt_vector.h>
#include <so/so_slow.h>
#include <so/status/so_status_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <ft/ft_entry.h>
#include <wn/wn_activate_desc.h>
#include <so/controller/so_controller_module_impl.h>
#include <types.h>

// Shared 1.0f and 0.0f from the Landmaster constructor and activation code.
extern "C" const float lbl_27_rodata_74B0, lbl_27_rodata_74BC;
