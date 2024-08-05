#include "quantum.h"

/*  ---------- LEFT HAND -----------   ---------- RIGHT HAND ---------- */

#ifdef ERGODOX_KEYBOARD
#define LAYOUT_minimalist(                                           \
        L11,L12,L13,L14,L15,                   R11,R12,R13,R14,R15,  \
        L21,L22,L23,L24,L25,                   R21,R22,R23,R24,R25,  \
        L31,L32,L33,L34,L35,                   R31,R32,R33,R34,R35,  \
        L43,L44,L53,                   R53, R42,R43)              \
    \
    /* matrix positions */                 \
{                                     \
    { KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO },   \
    { KC_NO, L11, L21, L31, KC_NO, KC_NO },     \
    { KC_NO, L12, L22, L32, KC_NO, KC_NO },     \
    { KC_NO, L13, L23, L33, L43, L53 },     \
    { KC_NO, L14, L24, L34, L44, KC_NO },     \
    { KC_NO, L15, L25, L35, KC_NO, KC_NO },   \
    { KC_NO, KC_NO, KC_NO,  KC_NO, KC_NO, KC_NO }, \
    \
    { KC_NO, KC_NO, KC_NO, KC_NO,KC_NO, KC_NO },  \
    { KC_NO, R11, R21, R31,KC_NO, KC_NO },    \
    { KC_NO, R12, R22, R32, R42, KC_NO },     \
    { KC_NO, R13, R23, R33, R43, R53 },     \
    { KC_NO, R14, R24, R34, KC_NO, KC_NO },     \
    { KC_NO, R15, R25, R35, KC_NO, KC_NO },     \
    { KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO }    \
}
#elif IRIS_KEYBOARD
#define LAYOUT_minimalist( \
     L11, L12, L13, L14, L15,           R10, R11, R12, R13, R14,  \
     L21, L22, L23, L24, L25,           R20, R21, R22, R23, R24,  \
     L31, L32, L33, L34, L35,           R30, R31, R32, R33, R34,  \
                    LT1, LT2, LT3, RT3, RT2, RT1 \
    ) \
    { \
        { KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO }, \
        { KC_NO, L11, L12, L13, L14, L15 }, \
        { KC_NO, L21, L22, L23, L24, L25 }, \
        { KC_NO, L31, L32, L33, L34, L35 }, \
        { KC_NO, KC_NO, KC_NO, LT1, LT2, LT3 }, \
        { KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO }, \
        { KC_NO, R14, R13, R12, R11, R10 }, \
        { KC_NO, R24, R23, R22, R21, R20 }, \
        { KC_NO, R34, R33, R32, R31, R30 }, \
        { KC_NO, KC_NO, KC_NO, RT1, RT2, RT3 } \
    }
#elif PLANCK_KEYBOARD
#define LAYOUT_minimalist( \
    k00, k01, k02, k03, k04,       k41, k42, k43, k44, k45, \
    k10, k11, k12, k13, k14,       k51, k52, k53, k54, k55, \
    k20, k21, k22, k23, k24,       k61, k62, k63, k64, k65, \
              k32, k73, k74,       k71, k72, k33 \
) { \
    { k00, k01, k02, k03, k04, KC_NO }, \
    { k10, k11, k12, k13, k14, KC_NO }, \
    { k20, k21, k22, k23, k24, KC_NO }, \
    { KC_NO, KC_NO, k32, k33, KC_NO, KC_NO }, \
    { KC_NO, k41, k42, k43, k44, k45 }, \
    { KC_NO, k51, k52, k53, k54, k55 }, \
    { KC_NO, k61, k62, k63, k64, k65 }, \
    { KC_NO, k71, k72, k73, k74, KC_NO } \
}
#elif CANTOR_REMIX
#define LAYOUT_minimalist( \
    k00, k01, k02, k03, k04,       k41, k42, k43, k44, k45, \
    k10, k11, k12, k13, k14,       k51, k52, k53, k54, k55, \
    k20, k21, k22, k23, k24,       k61, k62, k63, k64, k65, \
              k32, k73, k74,       k71, k72, k33 \
) { \
    { KC_NO, k00, k01, k02, k03, k04 }, \
    { KC_NO, k10, k11, k12, k13, k14 }, \
    { KC_NO, k20, k21, k22, k23, k24 }, \
    { k32, k73, k74, KC_NO, KC_NO, KC_NO }, \
    { k41, k42, k43, k44, k45, KC_NO }, \
    { k51, k52, k53, k54, k55, KC_NO }, \
    { k61, k62, k63, k64, k65, KC_NO }, \
    { k71, k72, k33, KC_NO, KC_NO, KC_NO }, \
}

#elif CYGNUS_KEYBOARD
#define LAYOUT_minimalist( \
    k00, k01, k02, k03, k04,       k41, k42, k43, k44, k45, \
    k10, k11, k12, k13, k14,       k51, k52, k53, k54, k55, \
    k20, k21, k22, k23, k24,       k61, k62, k63, k64, k65, \
              k32, k73, k74,       k71, k72, k33 \
) { \
    { k00, k01, k02, k03, k04 }, \
    { k10, k11, k12, k13, k14 }, \
    { k20, k21, k22, k23, k24 }, \
    { KC_NO, KC_NO,  k32, k73, k74 }, \
    { k45, k44, k43, k42, k41 }, \
    { k55, k54, k53, k52, k51 }, \
    { k65, k64, k63, k62, k61 }, \
    { KC_NO, KC_NO, k33, k72, k71 }, \
}


#else
// This is dummy to avoid compile error
#define LAYOUT_minimalist(                                           \
        L11,L12,L13,L14,L15,                   R11,R12,R13,R14,R15,  \
        L21,L22,L23,L24,L25,                   R21,R22,R23,R24,R25,  \
        L31,L32,L33,L34,L35,                   R31,R32,R33,R34,R35,  \
        L43,L44,L53,                   R53, R42,R43)              \
    \
    /* matrix positions */                 \
{                                     \
    { KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO },   \
    { KC_NO, L11, L21, L31, KC_NO, KC_NO },     \
    { KC_NO, L12, L22, L32, KC_NO, KC_NO },     \
    { KC_NO, L13, L23, L33, L43, L53 },     \
    { KC_NO, L14, L24, L34, L44, KC_NO },     \
    { KC_NO, L15, L25, L35, KC_NO, KC_NO },   \
    { KC_NO, KC_NO, KC_NO,  KC_NO, KC_NO, KC_NO }, \
    \
    { KC_NO, KC_NO, KC_NO, KC_NO,KC_NO, KC_NO },  \
    { KC_NO, R11, R21, R31,KC_NO, KC_NO },    \
    { KC_NO, R12, R22, R32, R42, KC_NO },     \
    { KC_NO, R13, R23, R33, R43, R53 },     \
    { KC_NO, R14, R24, R34, KC_NO, KC_NO },     \
    { KC_NO, R15, R25, R35, KC_NO, KC_NO },     \
    { KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO }    \
}
#endif
