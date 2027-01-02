#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <gf/gf_pad_system.h>
#include <mu/mu_menu_strings.h>
#include <types.h>

// Per-character CSS table entry (16 bytes). Stored at lbl_80455458, indexed by CSS selection kind (selchkind).
struct muCharColorInfo {
    u8 gmCharacterKind; // 0xFF if none
    u8 gmCharacterKind2; // alternate (e.g. Pokemon Trainer's sub-characters)
    u8 muCharKind;
    u8 stockchkind;
    u32 unk4;
    const u8* colors; // pairs of {charColorNo, fighterColorFileNo}, terminated by charColorNo == 0xC
    u8 isLarge : 1;
    u8 unkC : 7;
    u8 unkD[3];
};

extern muCharColorInfo lbl_80455458[];

// 3 bytes per MuCharKind (36 entries).
struct muCharKindInfo {
    u8 gmCharacterKind;
    u8 unlockIdx; // 14 for initially available characters
    u8 stockchkind;
};

extern const muCharKindInfo s_muCharKindInfo[];
// {gmCharacterKind, muCharKind} overrides.
extern const u8 s_muCharKindOverrides[7][2];
static const u8 s_teamColorNo[8] = {0, 1, 3};

// Stock icon / voice table entry (16 bytes), 61 entries. Stored at lbl_804556D8.
struct muStockInfo {
    u8 unk0;
    u8 unk1;
    u8 gmCharacterKind;
    u8 gmCharacterKind2;
    u8 unk4;
    u8 unk5[3];
    u32 voice;
    u8 voiceLengthE;
    u8 voiceLengthJ;
    u8 unkE[2];
};

extern muStockInfo lbl_804556D8[];

// Stage table entry (4 bytes), 41 entries.
struct muStageInfo {
    u8 srStageKind;
    u8 hideStageKind;
    u8 frameNo;
    u8 msgID;
};

extern const muStageInfo s_muStageInfo[];
extern const u8 s_muInfoMsgIDs[128];
// {srStageKind, muStageKind} overrides.
extern const u8 s_muStageKindOverrides[10][2];

struct GameGlobal;
extern GameGlobal* g_GameGlobal;
extern "C" int isLanguageJp__10GameGlobalFv(GameGlobal*);

// 8 bytes per entry. Stored at lbl_80455AA8.
struct muEntry8 {
    u32 unk0;
    u32 unk4;
};
extern muEntry8 lbl_80455AA8[];

class muMenu {
public:
    static int exchangeMuCharKindToGmCharacterKind(int, int, int);
    static int exchangeGmCharacterKindToMuCharKind(int);
    static int exchangeMuCharKindToMuSelchkind(int, int, int);
    static int exchangeMuSelchkindToMuCharKind(int, int, int);
    static int exchangeMuCharKindToMuStockchkind(int, int, int);
    static bool isCharUsable(int, int, int);
    static bool isCharRefered(int, int, int);
    static void setCharRefered(int, int, int);
    static int findCharTeamColorNo(int, int, int);
    static int exchangeMuStageKindToGmHideStageKind(int, int, int);
    static int getInfoMsgID(int, int, int);
    static int exchangeGmCharacterKind2MuStockchkind(int);
    static int exchangeGmCharacterKind2Something(int);
    static int exchangeMuStageKindToSrStageKind(int, int, int);
    static int exchangeSrStageKindToMuStageKind(int, int, int);
    static float getStageFrameNo(int, int, int);
    static int exchangeMuStageKindToMsgID(int, int, int);
    static int exchangeGmCharacterKind2MuSelchkind(int);
    static int exchangeMuSelchkind2GmCharacterKind(int);
    static int exchangeMuSelchkind2MuStockchkind(int);
    static int exchangeMuSelchkind2MuStockchkind(int, int, int);
    static int exchangeSelchkind2SelCharVoice(int);
    static int exchangeSelchkind2SelCharNarrationSndID(int, int, int);
    static int exchangeSelCharVoice2SelCharVoiceLengthE(int);
    static int exchangeSelCharVoice2SelCharVoiceLengthJ(int);
    static int getNumCharColor(int charKind, int, int);
    static int getCharColor(int charKind, int costume, int);
    static int getFighterColorFileNo(int charKind, int costume);
    static int getCharColorNo(int charKind, int fileNo);
    static bool isCharLargeSize(int charKind, int, int);
    static int getCpLevelMessageId(int cpLevel, int, int);
    static const char* exchangeMuStockchkind2MuCharName(int);
    static void startRumbleController(int, int, int);
    static int loadMenuSound();
    static bool isLoadFinishMenuSound();
    static void freeMenuSound();
};

int muMenu::exchangeMuCharKindToGmCharacterKind(int muCharKind, int, int) {
    return s_muCharKindInfo[muCharKind].gmCharacterKind;
}

int muMenu::exchangeGmCharacterKindToMuCharKind(int gmCharacterKind) {
    for (int i = 0; i < 7; i++) {
        if (gmCharacterKind == s_muCharKindOverrides[i][0]) {
            return s_muCharKindOverrides[i][1];
        }
    }
    int i;
    for (i = 0; i < 36; i++) {
        if (gmCharacterKind == s_muCharKindInfo[i].gmCharacterKind) {
            break;
        }
    }
    return i;
}

int muMenu::exchangeMuCharKindToMuSelchkind(int muCharKind, int, int) {
    int i;
    for (i = 0; i < 40; i++) {
        if (muCharKind == lbl_80455458[i].muCharKind) {
            break;
        }
    }
    return i;
}

int muMenu::exchangeMuSelchkindToMuCharKind(int selchkind, int, int) {
    return lbl_80455458[selchkind].muCharKind;
}

int muMenu::exchangeMuCharKindToMuStockchkind(int muCharKind, int, int) {
    return s_muCharKindInfo[muCharKind].stockchkind;
}

bool muMenu::isCharUsable(int muCharKind, int, int) {
    u32* bits = g_GameGlobal->getCharaAppFlag();
    int unlockIdx = s_muCharKindInfo[muCharKind].unlockIdx;
    if (unlockIdx != 0xE) {
        int bit = unlockIdx * 3 + 1;
        if (!(bits[bit / 32] & (1 << (bit % 32)))) {
            return false;
        }
    }
    return true;
}

static inline bool isCharFlagOn(const u32* bits, int bit) {
    if (bits[bit / 32] & (1 << (bit % 32))) {
        return true;
    }
    return false;
}

bool muMenu::isCharRefered(int muCharKind, int, int) {
    u32* bits = g_GameGlobal->getCharaAppFlag();
    int unlockIdx = s_muCharKindInfo[muCharKind].unlockIdx;
    if (unlockIdx == 0xE) {
        return true;
    }
    if (!isCharFlagOn(bits, unlockIdx * 3 + 2)) {
        return false;
    }
    return true;
}

void muMenu::setCharRefered(int muCharKind, int, int) {
    u32* bits = g_GameGlobal->getCharaAppFlag();
    int unlockIdx = s_muCharKindInfo[muCharKind].unlockIdx;
    if (unlockIdx != 0xE) {
        int bit = unlockIdx * 3 + 2;
        bits[bit / 32] |= 1 << (bit % 32);
    }
}

int muMenu::findCharTeamColorNo(int selchkind, int teamColor, int colorNo) {
    int want = s_teamColorNo[teamColor];
    for (; colorNo < getNumCharColor(selchkind, 0, 0); colorNo++) {
        if (want == lbl_80455458[selchkind].colors[colorNo * 2]) {
            break;
        }
    }
    return colorNo;
}

int muMenu::exchangeMuStageKindToGmHideStageKind(int muStageKind, int, int) {
    return s_muStageInfo[muStageKind].hideStageKind;
}

int muMenu::getInfoMsgID(int idx, int, int) {
    return s_muInfoMsgIDs[idx];
}

int muMenu::exchangeGmCharacterKind2MuStockchkind(int gmCharacterKind) {
    int i;
    for (i = 0; i < 61; i++) {
        if (gmCharacterKind == lbl_804556D8[i].gmCharacterKind || gmCharacterKind == lbl_804556D8[i].gmCharacterKind2) {
            break;
        }
    }
    if (i == 61) {
        i = 0;
    }
    return i;
}

int muMenu::exchangeGmCharacterKind2Something(int gmCharacterKind) {
    return lbl_804556D8[gmCharacterKind].unk0;
}

int muMenu::exchangeMuStageKindToSrStageKind(int muStageKind, int, int) {
    return s_muStageInfo[muStageKind].srStageKind;
}

int muMenu::exchangeSrStageKindToMuStageKind(int srStageKind, int, int) {
    for (int i = 0; i < 10; i++) {
        if (srStageKind == s_muStageKindOverrides[i][0]) {
            return s_muStageKindOverrides[i][1];
        }
    }
    int i;
    for (i = 0; i < 41; i++) {
        if (srStageKind == s_muStageInfo[i].srStageKind) {
            break;
        }
    }
    return i;
}

float muMenu::getStageFrameNo(int muStageKind, int, int) {
    return s_muStageInfo[muStageKind].frameNo;
}

int muMenu::exchangeMuStageKindToMsgID(int muStageKind, int, int) {
    return s_muStageInfo[muStageKind].msgID;
}

extern "C" int fn_800AF6F0(int idx) {
    return lbl_804556D8[idx].unk4;
}

int muMenu::exchangeGmCharacterKind2MuSelchkind(int gmCharacterKind) {
    int i;
    for (i = 0; i < 40; i++) {
        if (gmCharacterKind == lbl_80455458[i].gmCharacterKind || gmCharacterKind == lbl_80455458[i].gmCharacterKind2) {
            break;
        }
    }
    return i;
}

int muMenu::exchangeMuSelchkind2GmCharacterKind(int selchkind) {
    u32 kind = lbl_80455458[selchkind].gmCharacterKind;
    if (kind == 0xFF) {
        kind = 0x3E;
    }
    return kind;
}

int muMenu::exchangeMuSelchkind2MuStockchkind(int selchkind) {
    return lbl_80455458[selchkind].stockchkind;
}

int muMenu::exchangeMuSelchkind2MuStockchkind(int selchkind, int, int) {
    return lbl_80455458[selchkind].unk4;
}

int muMenu::exchangeSelchkind2SelCharVoice(int selchkind) {
    return lbl_804556D8[selchkind].voice;
}

int muMenu::exchangeSelchkind2SelCharNarrationSndID(int selchkind, int, int) {
    muStockInfo& stock = lbl_804556D8[lbl_80455458[selchkind].stockchkind];
    return stock.voice;
}

int muMenu::exchangeSelCharVoice2SelCharVoiceLengthE(int voice) {
    return lbl_804556D8[voice].voiceLengthE;
}

int muMenu::exchangeSelCharVoice2SelCharVoiceLengthJ(int voice) {
    return lbl_804556D8[voice].voiceLengthJ;
}

int muMenu::getNumCharColor(int charKind, int, int) {
    const u8* c = lbl_80455458[charKind].colors;
    int n = 0;
    while (*c != 0xC) {
        c += 2;
        n++;
    }
    return n;
}

extern "C" int fn_800AF904(int idx) {
    return lbl_804556D8[idx].unk1;
}

int muMenu::getCharColor(int charKind, int costume, int) {
    return lbl_80455458[charKind].colors[costume * 2];
}

int muMenu::getFighterColorFileNo(int charKind, int costume) {
    const u8* c = lbl_80455458[charKind].colors + costume * 2;
    return c[1];
}

int muMenu::getCharColorNo(int charKind, int colorNo) {
    const muCharColorInfo* info = &lbl_80455458[charKind];
    int n = getNumCharColor(charKind, 0, 0);
    for (int i = 0; i < n; i++) {
        if (colorNo == info->colors[i * 2]) {
            return i;
        }
    }
    return -1;
}

bool muMenu::isCharLargeSize(int charKind, int, int) {
    return lbl_80455458[charKind].isLarge;
}

int muMenu::getCpLevelMessageId(int cpLevel, int, int) {
    return cpLevel == 9 ? 0x18 : cpLevel + 0xF;
}

extern "C" u32 fn_800AFA04(int idx) {
    return lbl_80455AA8[idx].unk4;
}

extern "C" u32 fn_800AFA1C(int idx) {
    return lbl_80455AA8[idx].unk0;
}

const char* muMenu::exchangeMuStockchkind2MuCharName(int stockchkind) {
    if (isLanguageJp__10GameGlobalFv(g_GameGlobal)) {
        return g_muStockNamesJp[stockchkind];
    }
    return g_muStockNamesEn[stockchkind];
}

extern "C" const char* fn_800AFA8C(int idx) {
    if (isLanguageJp__10GameGlobalFv(g_GameGlobal)) {
        const char* name = g_muStockNameOverridesJp[idx];
        if (name == 0) {
            name = g_muStockNamesEn[idx];
        }
        return name;
    }
    return g_muStockNamesEn[idx];
}

void muMenu::startRumbleController(int controller, int strength, int setting) {
    bool enabled;
    if (setting >= 0) {
        enabled = g_GameGlobal->getNameRumbleSwitch(setting);
    } else {
        enabled = g_GameGlobal->getRumbleSetting(controller);
    }
    if (enabled) {
        gfPadSystem* pad = g_gfPadSystem;
        if (strength > 0) {
            pad->startMotor(controller, strength);
        } else {
            pad->startMotor(controller);
        }
    }
}

int muMenu::loadMenuSound() {
    return -1;
}

bool muMenu::isLoadFinishMenuSound() {
    return true;
}

void muMenu::freeMenuSound() {
}

// Indexed by MuCharKind. The final row uses stock index 61.
const muCharKindInfo s_muCharKindInfo[] = {
    { Character_Mario, 14, 0 },
    { Character_DonkeyKong, 14, 1 },
    { Character_Link, 14, 2 },
    { Character_Samus, 14, 3 },
    { Character_Yoshi, 14, 4 },
    { Character_Kirby, 14, 5 },
    { Character_Fox, 14, 6 },
    { Character_Pikachu, 14, 7 },
    { Character_Luigi, 2, 8 },
    { Character_CaptainFalcon, 4, 9 },
    { Character_Ness, 0, 10 },
    { Character_Bowser, 14, 11 },
    { Character_Peach, 14, 12 },
    { Character_Zelda, 14, 13 },
    { Character_IceClimbers, 14, 15 },
    { Character_Falco, 3, 18 },
    { Character_Ganondorf, 8, 19 },
    { Character_Wario, 14, 20 },
    { Character_MetaKnight, 14, 21 },
    { Character_Pit, 14, 22 },
    { Character_Olimar, 14, 24 },
    { Character_Lucas, 14, 25 },
    { Character_DiddyKong, 14, 26 },
    { Character_KingDedede, 14, 31 },
    { Character_Ike, 14, 33 },
    { Character_ROB, 7, 34 },
    { Character_Snake, 6, 40 },
    { Character_PokeLizardon_Trainer, 14, 27 },
    { Character_Lucario, 5, 32 },
    { Character_Marth, 1, 16 },
    { Character_MrGameAndWatch, 9, 17 },
    { Character_Jigglypuff, 11, 35 },
    { Character_ToonLink, 12, 37 },
    { Character_Wolf, 13, 39 },
    { Character_Sonic, 10, 41 },
    { Character_Mario, 14, 61 },
};

// Indexed by MuStageKind. The last ten rows use the separate Melee frame range.
const muStageInfo s_muStageInfo[] = {
    { Stages::BattleField, 12, 1, 0 },
    { Stages::FinalDestination, 12, 2, 1 },
    { Stages::DelfinoPlaza, 12, 3, 2 },
    { Stages::LuigiMansion, 0, 4, 3 },
    { Stages::MushroomyKingdom, 12, 5, 4 },
    { Stages::MarioCircuit, 12, 6, 5 },
    { Stages::_75m, 1, 7, 6 },
    { Stages::RumbleFalls, 12, 8, 7 },
    { Stages::PirateShip, 2, 9, 8 },
    { Stages::BridgeOfEldin, 12, 10, 9 },
    { Stages::Norfair, 12, 11, 10 },
    { Stages::FrigateOrpheon, 12, 12, 11 },
    { Stages::YoshiIsland, 12, 13, 12 },
    { Stages::Halberd, 12, 14, 13 },
    { Stages::LylatCruise, 12, 15, 14 },
    { Stages::PokemonStadium2, 12, 16, 15 },
    { Stages::SpearPillar, 3, 17, 16 },
    { Stages::PortTown, 12, 18, 17 },
    { Stages::Summit, 12, 19, 18 },
    { Stages::FlatZone2, 7, 20, 19 },
    { Stages::CastleSiege, 12, 21, 20 },
    { Stages::WarioWare, 12, 22, 21 },
    { Stages::DistantPlanet, 12, 23, 22 },
    { Stages::Skyworld, 12, 24, 23 },
    { Stages::MarioBros, 4, 25, 24 },
    { Stages::NewPorkCity, 12, 26, 25 },
    { Stages::Smashville, 12, 27, 26 },
    { Stages::ShadowMoses, 12, 28, 27 },
    { Stages::GreenHillZone, 6, 29, 28 },
    { Stages::PictoChat, 12, 30, 29 },
    { Stages::Hanenbow, 5, 31, 30 },
    { Stages::Temple, 12, 50, 31 },
    { Stages::YoshiIslandMelee, 12, 51, 32 },
    { Stages::JungleJapes, 8, 52, 33 },
    { Stages::Onett, 12, 53, 34 },
    { Stages::GreenGreens, 9, 54, 35 },
    { Stages::RainbowCruise, 12, 55, 36 },
    { Stages::Corneria, 12, 56, 37 },
    { Stages::BigBlue, 11, 57, 38 },
    { Stages::Brinstar, 12, 58, 39 },
    { Stages::PokemonStadium, 10, 59, 40 },
};

const u8 s_muInfoMsgIDs[128] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
    12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
    24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
    36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
    60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83,
    84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95,
    96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107,
    108, 109, 110, 111, 112, 113, 114, 115, 116,
};

const u8 s_muCharKindOverrides[][2] = {
    { Character_IceClimbers_Popo, 14 },
    { Character_IceClimbers_Nana, 14 },
    { Character_ZeroSuitSamus, 3 },
    { Character_Sheik, 13 },
    { Character_PokeLizardon_Trainer, 27 },
    { Character_PokeZenigame_Trainer, 27 },
    { Character_PokeFushigisou_Trainer, 27 },
};

const u8 s_muStageKindOverrides[][2] = {
    { 0, 0 },
    { 15, 13 },
    { 16, 13 },
    { 17, 13 },
    { 18, 41 },
    { 27, 20 },
    { Stages::Config, 41 },
    { 39, 41 },
    { Stages::Result, 41 },
    { 58, 41 },
};
