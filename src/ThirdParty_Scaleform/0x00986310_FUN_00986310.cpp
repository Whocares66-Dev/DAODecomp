#include <ctype.h>

typedef unsigned short wint_t;
extern "C" int __cdecl _towlower(int);
int FUN_00985740(const char*, const char*, int);

struct State {
    const char* unk0;
    const char* unk4;
    const char* unk8;
    unsigned unkC;
};

__forceinline int IsHex(int c) { return isxdigit(c); }
__forceinline int IsDigit(int c) { return isdigit(c); }
__forceinline int Lower(int c) { return _towlower(c); }

// Decodes an XML character entity at the current position.
// FUNCTION: 0x00986310
unsigned __fastcall FUN_00986310(State* state)
{
    if (state->unk0 < state->unk8) {
        state->unk4 = state->unk0;
        if (*state->unk4 == '&') {
            ++state->unk4;
            if (state->unk4 + 5 <= state->unk8) {
                if (!FUN_00985740(state->unk4, "quot;", 5)) {
                    state->unk4 += 5;
                    state->unkC = '"';
                    goto done;
                }
                if (!FUN_00985740(state->unk4, "apos;", 5)) {
                    state->unk4 += 5;
                    state->unkC = '\'';
                    goto done;
                }
                if (!FUN_00985740(state->unk4, "nbsp;", 5)) {
                    state->unk4 += 5;
                    state->unkC = 0xa0;
                    goto done;
                }
            }
            if (state->unk4 + 4 <= state->unk8 && !FUN_00985740(state->unk4, "amp;", 4)) {
                state->unk4 += 4;
                state->unkC = '&';
                goto done;
            }
            if (state->unk4 + 3 <= state->unk8) {
                if (!FUN_00985740(state->unk4, "lt;", 3)) {
                    state->unk4 += 3;
                    state->unkC = '<';
                    goto done;
                }
                if (!FUN_00985740(state->unk4, "gt;", 3)) {
                    state->unk4 += 3;
                    state->unkC = '>';
                    goto done;
                }
            }
            if (state->unk4 + 2 <= state->unk8 && *state->unk4 == '#') {
                ++state->unk4;
                unsigned value = 0;
                if ((wint_t)Lower(*state->unk4 == 'x')) {
                    ++state->unk4;
                    while (state->unk4 < state->unk8 && *state->unk4 != ';') {
                        if (!IsHex(*state->unk4)) {
                            value = -1;
                            break;
                        }
                        value <<= 4;
                        unsigned c = Lower(*state->unk4);
                        if ((unsigned char)(c - '0') <= 9)
                            value |= c & 15;
                        else if ((unsigned char)(c - 'a') <= 5)
                            value |= (((signed char)c - 1) & 15) + 10;
                        ++state->unk4;
                    }
                } else {
                    if (!IsDigit(*state->unk4)) {
                        value = -1;
                    } else {
                        while (state->unk4 < state->unk8 && *state->unk4 != ';') {
                            if (!IsDigit(*state->unk4)) {
                                value = -1;
                                break;
                            }
                            value = value * 10 + *state->unk4++ - '0';
                        }
                    }
                }
                while (state->unk4 < state->unk8 && *state->unk4 != ';')
                    ++state->unk4;
                if (*state->unk4 == ';')
                    ++state->unk4;
                if (value != -1)
                    state->unkC = value;
            }
        }
    done:
        return state->unkC;
    }
    return 0;
}
