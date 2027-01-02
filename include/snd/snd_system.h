#pragma once

#include <snd/snd_system_decl.h>

// Keep the two array helpers inline for callers. The sound manager needs their definitions
// after sndSystem's constructor to emit the NW4R destructors before the slot helpers.
inline sndSystem::sndHandle::sndHandle() {}
inline sndSystem::sndHandle::~sndHandle() {}
