#include "view_voice_key.h"

#include <f0_claude_remote_icons.h>

/* OK's row is left empty, as its hint keeps the word, and Back's, as its hold starts no voice. */
static const Icon* const view_voice_key_arrows[KeymapKeyMAX] = {
    [KeymapKeyUp] = &I_up,
    [KeymapKeyDown] = &I_down,
    [KeymapKeyLeft] = &I_left,
    [KeymapKeyRight] = &I_right,
};

const Icon* view_voice_key_arrow(KeymapKey key) {
    return view_voice_key_arrows[key];
}
