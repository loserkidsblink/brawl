#include <gf/gf_heap_layout.h>
#include <sr/sr_common.h>

// The arena index selects MEM1 (0) or MEM2 (1). Heap sizes are in bytes.
// The Font and Font2 IDs are absent from Heaps::HeapType.

gfHeapCreateInfo lbl_80421788[] = {
    { "System FW", Heaps::SystemFW, 0, 0x15100 },
    { "GameGlobal", Heaps::GameGlobal, 1, 0x32400 },
    { "Sound", Heaps::Sound, 1, 0xCC7C00 },
    { "WiiPad", Heaps::WiiPad, 1, 0x16100 },
    { "Thread", Heaps::Thread, 0, 0x7C00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421890[] = {
    { "RenderFifo", Heaps::RenderFifo, 0, 0x40100 },
    { "Network", Heaps::Network, 1, 0x166700 },
    { "System", Heaps::System, 0, 0x61500 },
    { "OverlayCommon", Heaps::OverlayCommon, 0, 0x51A700 },
    { "GlobalMode", Heaps::GlobalMode, 1, 0x3AF00 },
    { "Effect", Heaps::Effect, 0, 0x9ED00 },
    { "IteamResource", Heaps::IteamResource, 1, 0x2E9000 },
    { "InfoResource", Heaps::InfoResource, 0, 0x177200 },
    { "CommonResource", Heaps::CommonResource, 0, 0x232800 },
    { "Replay", Heaps::Replay, 1, 0x4B100 },
    { "MeleeFont", Heaps::MeleeFont, 0, 0x73C00 },
    { "Tmp", Heaps::Tmp, 0, 0x17200 },
    { "CopyFB", Heaps::CopyFB, 1, 0x12C200 },
    { "OverlayFighter1", Heaps::OverlayFighter1, 0, 0x48500 },
    { "OverlayFighter2", Heaps::OverlayFighter2, 0, 0x48500 },
    { "OverlayStage", Heaps::OverlayStage, 0, 0x70B00 },
    { "OverlayMenu", Heaps::OverlayMenu, 0, 0x47C00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421AD8[] = {
    { "OverlayFighter3", Heaps::OverlayFighter3, 0, 0x48500 },
    { "OverlayFighter4", Heaps::OverlayFighter4, 0, 0x48500 },
    { "FighterEffect", Heaps::FighterEffect, 1, 0x59B00 },
    { "FighterKirbyResource1", Heaps::FighterKirbyResource1, 1, 0x19B00 },
    { "FighterKirbyResource2", Heaps::FighterKirbyResource2, 1, 0x19B00 },
    { "FighterKirbyResource3", Heaps::FighterKirbyResource3, 1, 0x19B00 },
    { "Fighter1Resoruce", Heaps::Fighter1Resource, 1, 0x553400 },
    { "Fighter1Resoruce2", Heaps::Fighter1Resource2, 1, 0x87C00 },
    { "Fighter2Resoruce", Heaps::Fighter2Resource, 1, 0x553400 },
    { "Fighter2Resoruce2", Heaps::Fighter2Resource2, 1, 0x87C00 },
    { "Fighter3Resoruce", Heaps::Fighter3Resource, 1, 0x553400 },
    { "Fighter3Resoruce2", Heaps::Fighter3Resource2, 1, 0x87C00 },
    { "Fighter4Resoruce", Heaps::Fighter4Resource, 1, 0x553400 },
    { "Fighter4Resoruce2", Heaps::Fighter4Resource2, 1, 0x87C00 },
    { "FighterTechqniq", Heaps::FighterTechqniq, 1, 0x119B00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421CB8[] = {
    { "Fighter1Instance", Heaps::Fighter1Instance, 0, 0x52000 },
    { "Fighter2Instance", Heaps::Fighter2Instance, 0, 0x52000 },
    { "Fighter3Instance", Heaps::Fighter3Instance, 0, 0x52000 },
    { "Fighter4Instance", Heaps::Fighter4Instance, 0, 0x52000 },
    { "ItemInstance", Heaps::ItemInstance, 0, 0x14B900 },
    { "StageInstance", Heaps::StageInstance, 0, 0x80100 },
    { "Physics", Heaps::Physics, 0, 0xB3400 },
    { "AssistFigureResource", Heaps::AssistFigureResource, 1, 0x66700 },
    { "PokemonResource", Heaps::PokemonResource, 1, 0x100100 },
    { "InfoInstance", Heaps::InfoInstance, 0, 0x133400 },
    { "StageResoruce", Heaps::StageResource, 1, 0x666700 },
    { "ItemExtraResource", Heaps::ItemExtraResource, 1, 0x33400 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x99B00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421DB0[] = {
    { "StageCommonResource", Heaps::StageCommonResource, 1, 0x412000 },
    { "FighterEffect", Heaps::FighterEffect, 1, 0x59B00 },
    { "FighterKirbyResource1", Heaps::FighterKirbyResource1, 1, 0x19B00 },
    { "FighterKirbyResource2", Heaps::FighterKirbyResource2, 1, 0x19B00 },
    { "FighterKirbyResource3", Heaps::FighterKirbyResource3, 1, 0x19B00 },
    { "Fighter1Resoruce", Heaps::Fighter1Resource, 1, 0x553400 },
    { "Fighter1Resoruce2", Heaps::Fighter1Resource2, 1, 0x87C00 },
    { "Fighter2Resoruce", Heaps::Fighter2Resource, 1, 0x553400 },
    { "Fighter2Resoruce2", Heaps::Fighter2Resource2, 1, 0x87C00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421E60[] = {
    { "OverlayEnemy", Heaps::OverlayEnemy, 0, 0x98600 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421E80[] = {
    { "OverlayFighter3", Heaps::OverlayFighter3, 0, 0x48500 },
    { "OverlayFighter4", Heaps::OverlayFighter4, 0, 0x48500 },
    { "Fighter3Resoruce", Heaps::Fighter3Resource, 1, 0x553400 },
    { "Fighter3Resoruce2", Heaps::Fighter3Resource2, 1, 0x87C00 },
    { "Fighter4Resoruce", Heaps::Fighter4Resource, 1, 0x553400 },
    { "Fighter4Resoruce2", Heaps::Fighter4Resource2, 1, 0x87C00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421F20[] = {
    { "EnemyInstance", Heaps::EnemyInstance, 0, 0xCCE00 },
    { "WeaponInstance", Heaps::WeaponInstance, 0, 0x4CE00 },
    { "Fighter1Instance", Heaps::Fighter1Instance, 0, 0x52000 },
    { "Fighter2Instance", Heaps::Fighter2Instance, 0, 0x52000 },
    { "ItemInstance", Heaps::ItemInstance, 0, 0x14B900 },
    { "StageInstance", Heaps::StageInstance, 0, 0x80100 },
    { "Physics", Heaps::Physics, 0, 0xB3400 },
    { "InfoInstance", Heaps::InfoInstance, 0, 0x133400 },
    { "StageResoruce", Heaps::StageResource, 1, 0x1000100 },
    { "Menu Instance", Heaps::MenuInstance, 1, 0x66700 },
    { "ItemExtraResource", Heaps::ItemExtraResource, 1, 0x33400 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80421FF0[] = {
    { "StageInstance", Heaps::StageInstance, 0, 0x80100 },
    { "StageResoruce", Heaps::StageResource, 1, 0x480100 },
    { "Fighter1Instance", Heaps::Fighter1Instance, 0, 0x52000 },
    { "Fighter2Instance", Heaps::Fighter2Instance, 0, 0x52000 },
    { "ItemInstance", Heaps::ItemInstance, 0, 0x14B900 },
    { "InfoInstance", Heaps::InfoInstance, 0, 0x133400 },
    { "Physics", Heaps::Physics, 0, 0xB3400 },
    { "MenuResource", Heaps::MenuResource, 1, 0x600100 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x123E00 },
    { "ItemExtraResource", Heaps::ItemExtraResource, 1, 0x33400 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_804220A0[] = {
    { "Font", 0x2F, 1, 0xC2200 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_804220C0[] = {
    { "Font2", 0x31, 1, 0x53D800 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_804220E0[] = {
    { "Fighter1Instance", Heaps::Fighter1Instance, 0, 0x52000 },
    { "Fighter2Instance", Heaps::Fighter2Instance, 0, 0x52000 },
    { "Fighter3Instance", Heaps::Fighter3Instance, 0, 0x52000 },
    { "Fighter4Instance", Heaps::Fighter4Instance, 0, 0x52000 },
    { "ItemInstance", Heaps::ItemInstance, 0, 0x14B900 },
    { "StageInstance", Heaps::StageInstance, 0, 0x80100 },
    { "Physics", Heaps::Physics, 0, 0xB3400 },
    { "InfoInstance", Heaps::InfoInstance, 0, 0x133400 },
    { "StageResoruce", Heaps::StageResource, 1, 0x480100 },
    { "Menu Instance", Heaps::MenuInstance, 1, 0x66700 },
    { "ItemExtraResource", Heaps::ItemExtraResource, 1, 0x33400 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_804221A0[] = {
    { "MenuResource", Heaps::MenuResource, 1, 0xABAF00 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x3B3400 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_804221E8[] = {
    { "MenuResource", Heaps::MenuResource, 1, 0xC99B00 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x4EB900 },
    { "InfoExtraResource", Heaps::InfoExtraResource, 1, 0xDE6700 },
    { "Physics", Heaps::Physics, 0, 0x4CE00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80422238[] = {
    { "MenuResource", Heaps::MenuResource, 1, 0x1900100 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x4EB900 },
    { "InfoExtraResource", Heaps::InfoExtraResource, 0, 0x4CE00 },
    { "Physics", Heaps::Physics, 0, 0x4CE00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80422288[] = {
    { "MenuResource", Heaps::MenuResource, 1, 0x800100 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x46B900 },
    { "InfoExtraResource", Heaps::InfoExtraResource, 1, 0x1100100 },
    { "Physics", Heaps::Physics, 0, 0xB3400 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_804222D8[] = {
    { "Fighter1Instance", Heaps::Fighter1Instance, 0, 0x52000 },
    { "Fighter2Instance", Heaps::Fighter2Instance, 0, 0x52000 },
    { "Fighter3Instance", Heaps::Fighter3Instance, 0, 0x52000 },
    { "Fighter4Instance", Heaps::Fighter4Instance, 0, 0x52000 },
    { "StageInstance", Heaps::StageInstance, 0, 0x80100 },
    { "StageResoruce", Heaps::StageResource, 1, 0x2CCE00 },
    { "Physics", Heaps::Physics, 0, 0xB3400 },
    { "ItemInstance", Heaps::ItemInstance, 0, 0x33400 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x2B3400 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80422378[] = {
    { "MenuResource", Heaps::MenuResource, 1, 0x666700 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x3B3400 },
    { "InfoExtraResource", Heaps::InfoExtraResource, 0, 0x1CCE00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_804223B8[] = {
    { "StageResoruce", Heaps::StageResource, 1, 0x400100 },
    { "MenuResource", Heaps::MenuResource, 1, 0xA00100 },
    { "MenuInstance", Heaps::MenuInstance, 0, 0x380100 },
    { "Fighter1Instance", Heaps::Fighter1Instance, 0, 0x52000 },
    { "StageInstance", Heaps::StageInstance, 0, 0x80100 },
    { "InfoInstance", Heaps::InfoInstance, 0, 0x133400 },
    { "Physics", Heaps::Physics, 1, 0xB3400 },
    { "FighterEffect", Heaps::FighterEffect, 1, 0x59B00 },
    { "FighterKirbyResource1", Heaps::FighterKirbyResource1, 1, 0x19B00 },
    { "FighterKirbyResource2", Heaps::FighterKirbyResource2, 1, 0x19B00 },
    { "FighterKirbyResource3", Heaps::FighterKirbyResource3, 1, 0x19B00 },
    { "Fighter1Resoruce", Heaps::Fighter1Resource, 1, 0x553400 },
    { "Fighter1Resoruce2", Heaps::Fighter1Resource2, 1, 0x87C00 },
    { 0, Heaps::Invalid, 1, 0x0 },
};

gfHeapCreateInfo lbl_80422498[] = {
    { "StageInstance", Heaps::StageInstance, 0, 0x400100 },
    { "StageResoruce", Heaps::StageResource, 1, 0xC00100 },
    { "MenuResource", Heaps::MenuResource, 1, 0x1000100 },
    { 0, Heaps::Invalid, 1, 0x0 },
};
