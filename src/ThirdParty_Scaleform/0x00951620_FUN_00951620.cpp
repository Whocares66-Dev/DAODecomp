struct ColorTarget {
    void FUN_00916630(const unsigned char* color);
};

struct BackgroundState {
    int pad00[7];
    int fallback; // +0x1c
    int pad20[4];
    ColorTarget embedded; // +0x30
    int pad34[183];
    ColorTarget* target; // +0x310
};

struct Color {
    unsigned char pad[4];
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    void FUN_00951620(BackgroundState* state);
};

extern const char DAT_00B4C714[];
void FUN_009105e0(BackgroundState*, const char*, unsigned, unsigned, unsigned);

// Forwards a color to the target and logs the background color.
// FUNCTION: 0x00951620
void Color::FUN_00951620(BackgroundState* state) {
    ColorTarget* target = state->target;
    if (!target)
        target = &state->embedded;
    target->FUN_00916630(&red);
    FUN_009105e0((BackgroundState*)((char*)state + 0x1c), DAT_00B4C714, blue, green, red);
}
