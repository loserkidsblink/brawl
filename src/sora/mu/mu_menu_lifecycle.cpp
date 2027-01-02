#include <gm/gm_lib.h>
#include <mu/mu_menu_data.h>
#include <snd/snd_id.h>
#include <mu/menu.h>
#include <types.h>

// Controller entry points are named by the symbol map; their linker symbols
// remain unchanged until their own units are decompiled.
extern "C" void fn_800B96E8(muMenuController*, int);
extern "C" void fn_800B9984(muMenuController*);

void muMenu::init() {}

void muMenu::start() {
    fn_800B96E8(&m_menuControllers[0], 0);
    fn_800B96E8(&m_menuControllers[1], 1);
    fn_800B96E8(&m_menuControllers[2], 2);
    fn_800B96E8(&m_menuControllers[3], 3);
    fn_800B96E8(&m_menuControllers[4], 0xF0);
}

s32 muMenu::process() {
    muMenuController* controller = m_menuControllers;
    int i = 0;
    do {
        fn_800B9984(controller);
        ++i;
        ++controller;
    } while (i < 5);
    return 0;
}

s32 muMenu::exit() {
    return 0;
}

// Each list pairs a character color with a costume file number. Color 12 ends the list.
static u8 s_colorsMario[] = { 0, 0, 9, 6, 1, 3, 2, 4, 8, 5, 3, 2, 12, 0 };
static u8 s_colorsDonkey[] = { 7, 0, 8, 4, 0, 1, 1, 3, 3, 2, 9, 5, 12, 0 };
static u8 s_colorsLink[] = { 3, 0, 0, 1, 1, 3, 9, 5, 2, 6, 8, 4, 12, 0 };
static u8 s_colorsSamus[] = { 2, 0, 1, 3, 0, 1, 8, 5, 4, 4, 3, 2, 12, 0 };
static u8 s_colorsSZeroSuit[] = { 5, 0, 1, 3, 0, 1, 8, 5, 4, 4, 3, 2, 12, 0 };
static u8 s_colorsYoshi[] = { 3, 0, 0, 1, 1, 3, 2, 4, 6, 5, 5, 6, 12, 0 };
static u8 s_colorsKirby[] = { 6, 0, 2, 4, 1, 3, 0, 1, 3, 2, 9, 5, 12, 0 };
static u8 s_colorsFox[] = { 7, 0, 8, 4, 0, 1, 3, 2, 1, 3, 9, 5, 12, 0 };
static u8 s_colorsPikachu[] = { 2, 0, 0, 1, 3, 2, 1, 3, 12, 0 };
static u8 s_colorsLuigi[] = { 3, 0, 10, 5, 0, 1, 1, 3, 11, 4, 4, 6, 12, 0 };
static u8 s_colorsCaptain[] = { 5, 0, 8, 4, 0, 1, 3, 2, 1, 3, 6, 5, 12, 0 };
static u8 s_colorsNess[] = { 0, 0, 9, 5, 2, 4, 3, 2, 1, 3, 8, 6, 12, 0 };
static u8 s_colorsKoopa[] = { 3, 0, 8, 4, 0, 1, 1, 3, 9, 5, 7, 6, 12, 0 };
static u8 s_colorsPeach[] = { 6, 0, 10, 5, 0, 1, 1, 3, 3, 2, 9, 4, 12, 0 };
static u8 s_colorsZelda[] = { 9, 0, 0, 1, 1, 3, 4, 5, 3, 2, 8, 4, 12, 0 };
static u8 s_colorsSheik[] = { 9, 0, 0, 1, 1, 3, 4, 5, 3, 2, 8, 4, 12, 0 };
static u8 s_colorsPopo[] = { 4, 0, 0, 1, 1, 3, 8, 4, 3, 2, 9, 5, 12, 0 };
static u8 s_colorsMarth[] = { 5, 0, 0, 1, 3, 2, 8, 4, 9, 5, 1, 3, 12, 0 };
static u8 s_colorsGameWatch[] = { 8, 0, 0, 1, 2, 4, 1, 3, 3, 2, 5, 5, 12, 0 };
static u8 s_colorsFalco[] = { 9, 0, 10, 5, 1, 3, 0, 1, 3, 2, 8, 4, 12, 0 };
static u8 s_colorsGanon[] = { 4, 0, 8, 4, 1, 3, 3, 2, 0, 1, 7, 5, 12, 0 };
static u8 s_colorsWario[] = { 5, 0, 0, 1, 2, 5, 3, 2, 8, 4, 1, 3, 2, 6, 0, 7, 1, 9, 3, 8, 7, 10, 9, 11, 12, 0 };
static u8 s_colorsMetaKnight[] = { 4, 0, 9, 4, 0, 1, 3, 2, 1, 3, 6, 5, 12, 0 };
static u8 s_colorsPit[] = { 9, 0, 2, 4, 0, 1, 3, 2, 1, 3, 8, 5, 12, 0 };
static u8 s_colorsPikmin[] = { 2, 0, 9, 4, 0, 1, 8, 5, 3, 2, 1, 3, 12, 0 };
static u8 s_colorsLucas[] = { 2, 0, 7, 4, 0, 1, 1, 3, 3, 2, 4, 5, 12, 0 };
static u8 s_colorsDiddy[] = { 0, 0, 2, 5, 6, 4, 4, 6, 3, 2, 1, 3, 12, 0 };
static u8 s_colorsPokeTrainer[] = { 2, 0, 0, 1, 3, 2, 1, 3, 7, 4, 12, 0 };
static u8 s_colorsPokeLizardon[] = { 2, 0, 0, 1, 3, 2, 1, 3, 7, 4, 12, 0 };
static u8 s_colorsPokeZenigame[] = { 2, 0, 0, 1, 3, 2, 1, 3, 7, 4, 12, 0 };
static u8 s_colorsPokeFushigisou[] = { 2, 0, 0, 1, 3, 2, 1, 3, 7, 4, 12, 0 };
static u8 s_colorsDedede[] = { 0, 0, 6, 6, 3, 2, 4, 5, 1, 3, 7, 4, 12, 0 };
static u8 s_colorsLucario[] = { 1, 0, 0, 1, 5, 4, 9, 5, 3, 2, 12, 0 };
static u8 s_colorsIke[] = { 5, 0, 2, 5, 0, 1, 1, 3, 3, 2, 7, 4, 12, 0 };
static u8 s_colorsRobot[] = { 0, 0, 9, 6, 2, 5, 6, 4, 1, 3, 3, 2, 12, 0 };
static u8 s_colorsPurin[] = { 6, 0, 0, 1, 9, 4, 1, 3, 3, 2, 12, 0 };
static u8 s_colorsToonLink[] = { 3, 0, 0, 1, 1, 3, 4, 4, 7, 5, 8, 6, 12, 0 };
static u8 s_colorsWolf[] = { 11, 0, 0, 1, 8, 4, 3, 2, 1, 3, 9, 5, 12, 0 };
static u8 s_colorsSnake[] = { 5, 0, 0, 1, 1, 3, 9, 4, 3, 2, 7, 5, 12, 0 };
static u8 s_colorsSonic[] = { 1, 0, 8, 5, 2, 4, 3, 2, 0, 1, 12, 0 };

// Indexed by MuSelchkind.
muCharColorInfo g_muCharColors[] = {
    { Character_Mario, Character_Invalid, Menu_Char_Mario, Stockch_Mario, snd_vc_select_mario, s_colorsMario, 0 },
    { Character_DonkeyKong, Character_Invalid, Menu_Char_Donkey, Stockch_Donkey, snd_vc_select_donkey, s_colorsDonkey, 1 },
    { Character_Link, Character_Invalid, Menu_Char_Link, Stockch_Link, snd_vc_select_link, s_colorsLink, 0 },
    { Character_Samus, Character_Invalid, Menu_Char_Samus, Stockch_Samus, snd_vc_select_samus, s_colorsSamus, 0 },
    { Character_ZeroSuitSamus, Character_Invalid, Menu_Char_Samus, Stockch_SZeroSuit, snd_vc_select_szerosuit, s_colorsSZeroSuit, 0 },
    { Character_Yoshi, Character_Invalid, Menu_Char_Yoshi, Stockch_Yoshi, snd_vc_select_yoshi, s_colorsYoshi, 0 },
    { Character_Kirby, Character_Invalid, Menu_Char_Kirby, Stockch_Kirby, snd_vc_select_kirby, s_colorsKirby, 0 },
    { Character_Fox, Character_Invalid, Menu_Char_Fox, Stockch_Fox, snd_vc_select_fox, s_colorsFox, 0 },
    { Character_Pikachu, Character_Invalid, Menu_Char_Pikachu, Stockch_Pikachu, snd_vc_select_pikachu, s_colorsPikachu, 0 },
    { Character_Luigi, Character_Invalid, Menu_Char_Luigi, Stockch_Luigi, snd_vc_select_luigi, s_colorsLuigi, 0 },
    { Character_CaptainFalcon, Character_Invalid, Menu_Char_Captain, Stockch_Captain, snd_vc_select_captain, s_colorsCaptain, 0 },
    { Character_Ness, Character_Invalid, Menu_Char_Ness, Stockch_Ness, snd_vc_select_ness, s_colorsNess, 0 },
    { Character_Bowser, Character_GigaBowser, Menu_Char_Koopa, Stockch_Koopa, snd_vc_select_koopa, s_colorsKoopa, 1 },
    { Character_Peach, Character_Invalid, Menu_Char_Peach, Stockch_Peach, snd_vc_select_peach, s_colorsPeach, 0 },
    { Character_Zelda, Character_Invalid, Menu_Char_Zelda, Stockch_Zelda, snd_vc_select_zelda, s_colorsZelda, 0 },
    { Character_Sheik, Character_Invalid, Menu_Char_Zelda, Stockch_Sheik, snd_vc_select_sheik, s_colorsSheik, 0 },
    { Character_IceClimbers, Character_Invalid, Menu_Char_Popo, Stockch_Popo, snd_vc_select_iceclimber, s_colorsPopo, 0 },
    { Character_Marth, Character_Invalid, Menu_Char_Marth, Stockch_Marth, snd_vc_select_marth, s_colorsMarth, 0 },
    { Character_MrGameAndWatch, Character_Invalid, Menu_Char_GameWatch, Stockch_GameWatch, snd_vc_select_gamewatch, s_colorsGameWatch, 0 },
    { Character_Falco, Character_Invalid, Menu_Char_Falco, Stockch_Falco, snd_vc_select_falco, s_colorsFalco, 0 },
    { Character_Ganondorf, Character_Invalid, Menu_Char_Ganon, Stockch_Ganon, snd_vc_select_ganon, s_colorsGanon, 1 },
    { Character_Wario, Character_WarioMan, Menu_Char_Wario, Stockch_Wario, snd_vc_select_wario, s_colorsWario, 0 },
    { Character_MetaKnight, Character_Invalid, Menu_Char_MetaKnight, Stockch_MetaKnight, snd_vc_select_metaknight, s_colorsMetaKnight, 0 },
    { Character_Pit, Character_Invalid, Menu_Char_Pit, Stockch_Pit, snd_vc_select_pit, s_colorsPit, 0 },
    { Character_Olimar, Character_Invalid, Menu_Char_Pikmin, Stockch_Pikmin, snd_vc_select_pikmin, s_colorsPikmin, 0 },
    { Character_Lucas, Character_Invalid, Menu_Char_Lucas, Stockch_Lucas, snd_vc_select_lucas, s_colorsLucas, 0 },
    { Character_DiddyKong, Character_Invalid, Menu_Char_Diddy, Stockch_Diddy, snd_vc_select_diddy, s_colorsDiddy, 0 },
    { Character_Invalid, Character_Invalid, Menu_Char_PokeTrainer, Stockch_PokeTrainer, snd_vc_select_poketrainer, s_colorsPokeTrainer, 1 },
    { Character_PokeLizardon_Trainer, Character_PokeLizardon_Solo, Menu_Char_PokeTrainer, Stockch_PokeLizardon, snd_vc_select_pokelizardon, s_colorsPokeLizardon, 1 },
    { Character_PokeZenigame_Trainer, Character_PokeZenigame_Solo, Menu_Char_PokeTrainer, Stockch_PokeZenigame, snd_vc_select_pokezenigame, s_colorsPokeZenigame, 1 },
    { Character_PokeFushigisou_Trainer, Character_PokeFushigisou_Solo, Menu_Char_PokeTrainer, Stockch_PokeFushigisou, snd_vc_select_pokefushigisou, s_colorsPokeFushigisou, 1 },
    { Character_KingDedede, Character_Invalid, Menu_Char_Dedede, Stockch_Dedede, snd_vc_select_dedede, s_colorsDedede, 1 },
    { Character_Lucario, Character_Invalid, Menu_Char_Lucario, Stockch_Lucario, snd_vc_select_lucario, s_colorsLucario, 0 },
    { Character_Ike, Character_Invalid, Menu_Char_Ike, Stockch_Ike, snd_vc_select_ike, s_colorsIke, 0 },
    { Character_ROB, Character_Invalid, Menu_Char_Robot, Stockch_Robot, snd_vc_select_robot, s_colorsRobot, 1 },
    { Character_Jigglypuff, Character_Invalid, Menu_Char_Purin, Stockch_Purin, snd_vc_select_purin, s_colorsPurin, 0 },
    { Character_ToonLink, Character_Invalid, Menu_Char_ToonLink, Stockch_ToonLink, snd_vc_select_toonlink, s_colorsToonLink, 0 },
    { Character_Wolf, Character_Invalid, Menu_Char_Wolf, Stockch_Wolf, snd_vc_select_wolf, s_colorsWolf, 0 },
    { Character_Snake, Character_Invalid, Menu_Char_Snake, Stockch_Snake, snd_vc_select_snake, s_colorsSnake, 0 },
    { Character_Sonic, Character_Invalid, Menu_Char_Sonic, Stockch_Sonic, snd_vc_select_sonic, s_colorsSonic, 0 },
};

// Indexed by MuStockchkind. Voice lengths are stored in English, Japanese order.
muStockInfo g_muStockInfo[] = {
    { 0, 1, Character_Mario, Character_Invalid, 0, { 0 }, snd_se_narration_characall_mario, 53, 53 },
    { 1, 1, Character_DonkeyKong, Character_Invalid, 1, { 0 }, snd_se_narration_characall_Donkey, 61, 61 },
    { 2, 1, Character_Link, Character_Invalid, 2, { 0 }, snd_se_narration_characall_Link, 42, 42 },
    { 3, 1, Character_Samus, Character_Invalid, 3, { 0 }, snd_se_narration_characall_Samus, 43, 43 },
    { 4, 1, Character_Yoshi, Character_Invalid, 4, { 0 }, snd_se_narration_characall_Yoshi, 37, 37 },
    { 5, 1, Character_Kirby, Character_Invalid, 5, { 0 }, snd_se_narration_characall_Kirby, 39, 39 },
    { 6, 1, Character_Fox, Character_Invalid, 6, { 0 }, snd_se_narration_characall_Fox, 34, 34 },
    { 7, 1, Character_Pikachu, Character_Invalid, 7, { 0 }, snd_se_narration_characall_Pikachu, 42, 42 },
    { 8, 1, Character_Luigi, Character_Invalid, 0, { 0 }, snd_se_narration_characall_Luigi, 52, 52 },
    { 9, 1, Character_CaptainFalcon, Character_Invalid, 8, { 0 }, snd_se_narration_characall_Captain, 72, 72 },
    { 10, 1, Character_Ness, Character_Invalid, 9, { 0 }, snd_se_narration_characall_Ness, 34, 34 },
    { 11, 1, Character_Bowser, Character_GigaBowser, 0, { 0 }, snd_se_narration_characall_Koopa, 38, 51 },
    { 12, 1, Character_Peach, Character_Invalid, 0, { 0 }, snd_se_narration_characall_Peach, 35, 35 },
    { 13, 1, Character_Zelda, Character_Invalid, 2, { 0 }, snd_se_narration_characall_Zelda, 44, 44 },
    { 14, 1, Character_Sheik, Character_Invalid, 2, { 0 }, snd_se_narration_characall_Shiek, 43, 43 },
    { 15, 1, Character_IceClimbers, Character_Invalid, 10, { 0 }, snd_se_narration_characall_Iceclimber, 56, 94 },
    { 16, 1, Character_Marth, Character_Invalid, 14, { 0 }, snd_se_narration_characall_Marth, 41, 41 },
    { 17, 1, Character_MrGameAndWatch, Character_Invalid, 17, { 0 }, snd_se_narration_characall_GameWatch, 102, 102 },
    { 18, 1, Character_Falco, Character_Invalid, 6, { 0 }, snd_se_narration_characall_Falco, 37, 37 },
    { 19, 1, Character_Ganondorf, Character_Invalid, 2, { 0 }, snd_se_narration_characall_Ganon, 55, 55 },
    { 37, 1, Character_Wario, Character_WarioMan, 11, { 0 }, snd_se_narration_characall_Wario, 49, 49 },
    { 21, 1, Character_MetaKnight, Character_Invalid, 5, { 0 }, snd_se_narration_characall_Metaknight, 61, 61 },
    { 22, 1, Character_Pit, Character_Invalid, 12, { 0 }, snd_se_narration_characall_Pit, 30, 30 },
    { 23, 1, Character_ZeroSuitSamus, Character_Invalid, 3, { 0 }, snd_se_narration_characall_SZerosuit, 92, 92 },
    { 24, 1, Character_Olimar, Character_Invalid, 13, { 0 }, snd_se_narration_characall_Pikmin, 87, 38 },
    { 25, 1, Character_Lucas, Character_Invalid, 9, { 0 }, snd_se_narration_characall_Lucas, 38, 38 },
    { 26, 1, Character_DiddyKong, Character_Invalid, 1, { 0 }, snd_se_narration_characall_Diddy, 61, 61 },
    { 27, 1, Character_Invalid, Character_Invalid, 7, { 0 }, snd_se_narration_characall_PokeTrainer, 85, 81 },
    { 28, 1, Character_PokeLizardon_Trainer, Character_PokeLizardon_Solo, 7, { 0 }, snd_se_narration_characall_PokeLizardon, 75, 74 },
    { 29, 1, Character_PokeZenigame_Trainer, Character_PokeZenigame_Solo, 7, { 0 }, snd_se_narration_characall_PokeZenigame, 52, 71 },
    { 30, 1, Character_PokeFushigisou_Trainer, Character_PokeFushigisou_Solo, 7, { 0 }, snd_se_narration_characall_PokeFushigisou, 80, 60 },
    { 31, 1, Character_KingDedede, Character_Invalid, 5, { 0 }, snd_se_narration_characall_Dedede, 48, 73 },
    { 32, 1, Character_Lucario, Character_Invalid, 7, { 0 }, snd_se_narration_characall_Lucario, 64, 64 },
    { 33, 1, Character_Ike, Character_Invalid, 14, { 0 }, snd_se_narration_characall_Ike, 31, 31 },
    { 34, 1, Character_ROB, Character_Invalid, 15, { 0 }, snd_se_narration_characall_Robot, 53, 48 },
    { 36, 1, Character_Jigglypuff, Character_Invalid, 7, { 0 }, snd_se_narration_characall_Purin, 55, 59 },
    { 39, 1, Character_Invalid, Character_Invalid, 0, { 0 }, snd_se_narration_characall_mario, 85, 85 },
    { 40, 1, Character_ToonLink, Character_Invalid, 2, { 0 }, snd_se_narration_characall_Toonlink, 55, 55 },
    { 41, 1, Character_Invalid, Character_Invalid, 2, { 0 }, snd_se_narration_characall_Zelda, 41, 41 },
    { 43, 1, Character_Wolf, Character_Invalid, 6, { 0 }, snd_se_narration_characall_Wolf, 41, 41 },
    { 45, 1, Character_Snake, Character_Invalid, 16, { 0 }, snd_se_narration_characall_Snake, 48, 48 },
    { 46, 1, Character_Sonic, Character_Invalid, 18, { 0 }, snd_se_narration_characall_Sonic, 50, 50 },
    { 50, 5, Character_Invalid, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 60, 1, Character_Invalid, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 61, 5, Character_Invalid, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 99, 1, Character_Boss_PeteyPiranha, Character_Invalid, 0, { 0 }, snd_se_invalid, 0, 0 },
    { 100, 1, Character_Boss_Rayquaza, Character_Invalid, 7, { 0 }, snd_se_invalid, 0, 0 },
    { 101, 1, Character_Boss_PorkyStatue, Character_Invalid, 9, { 0 }, snd_se_invalid, 0, 0 },
    { 102, 1, Character_Boss_Porky, Character_Invalid, 9, { 0 }, snd_se_invalid, 0, 0 },
    { 103, 1, Character_Boss_Galloem, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 104, 1, Character_Boss_Ridley, Character_Invalid, 3, { 0 }, snd_se_invalid, 0, 0 },
    { 105, 1, Character_Boss_Duon, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 106, 1, Character_Boss_MetaRidley, Character_Invalid, 3, { 0 }, snd_se_invalid, 0, 0 },
    { 107, 1, Character_Boss_Tabuu, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 108, 1, Character_Boss_MasterHand, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 109, 1, Character_Boss_CrazyHand, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
    { 62, 1, Character_Alloy_Red, Character_Invalid, 19, { 0 }, snd_se_narration_characall_Zako, 137, 137 },
    { 64, 1, Character_Alloy_Blue, Character_Invalid, 19, { 0 }, snd_se_narration_characall_Zako, 137, 137 },
    { 63, 1, Character_Alloy_Yellow, Character_Invalid, 19, { 0 }, snd_se_narration_characall_Zako, 137, 137 },
    { 65, 1, Character_Alloy_Green, Character_Invalid, 19, { 0 }, snd_se_narration_characall_Zako, 137, 137 },
    { 98, 1, Character_Invalid, Character_Invalid, 19, { 0 }, snd_se_invalid, 0, 0 },
};

muEntry8 g_muEntryPairs[] = {
    { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 6, 5 },
    { 7, 6 }, { 8, 7 }, { 9, 8 }, { 10, 9 }, { 12, 10 }, { 13, 11 },
    { 15, 12 }, { 16, 13 }, { 18, 14 }, { 19, 15 }, { 20, 16 }, { 23, 17 },
    { 24, 18 }, { 26, 20 }, { 27, 21 }, { 28, 22 }, { 29, 23 }, { 31, 24 },
    { 32, 25 }, { 33, 26 }, { 34, 27 }, { 36, 28 }, { 37, 29 }, { 38, 30 },
    { 39, 31 }, { 40, 33 }, { 41, 34 }, { 42, 35 }, { 43, 36 }, { 44, 37 },
    { 46, 38 }, { 49, 39 }, { 50, 40 }, { 52, 41 }, { 53, 42 }, { 54, 43 },
    { 55, 44 }, { 72, 45 }, { 56, 46 }, { 57, 47 }, { 58, 48 }, { 60, 49 },
    { 61, 50 }, { 63, 51 }, { 64, 52 }, { 65, 53 }, { 66, 54 }, { 67, 55 },
    { 68, 56 }, { 69, 57 },
};
