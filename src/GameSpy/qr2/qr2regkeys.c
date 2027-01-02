#include <types.h>
#include <GameSpy/qr2/qr2regkeys.h>

// Index 0 is empty. Keys 1 through 30 use the IDs in qr2regkeys.h.
// BYTES: the original table has 254 slots even though the registration
// function accepts MAX_REGISTERED_KEYS as an inclusive upper bound.
const char* qr2_registered_key_list[MAX_REGISTERED_KEYS] = {
    "",            "hostname",  "gamename",    "gamever",      "hostport",
    "mapname",     "gametype",  "gamevariant", "numplayers",   "numteams",
    "maxplayers",  "gamemode",  "teamplay",    "fraglimit",    "teamfraglimit",
    "timeelapsed", "timelimit", "roundtime",   "roundelapsed", "password",
    "groupid",     "player_",   "score_",      "skill_",       "ping_",
    "team_",       "deaths_",   "pid_",        "team_t",       "score_t",
    "nn_groupid",
};

// Function body derived from https://github.com/jj-link/brawl; it follows the
// GameSpy SDK's qr2regkeys.c.

// TODO: clean up, give variables real names
void fn_8037B354(int keyid, const char* key) {
    if (keyid < NUM_RESERVED_KEYS || keyid > MAX_REGISTERED_KEYS) {
        return;
    }
    qr2_registered_key_list[keyid] = key;
}
