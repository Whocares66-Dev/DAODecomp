class GFxASCharacter {
public:
    void FUN_0097BBE0(int a, int b, int c);
};

class GFxSpriteCallTarget {
public:
    void FUN_009DB0C0(int a, int b);
};

class GFxSprite : public GFxASCharacter {
public:
    char pad0[0x38];
    GFxSpriteCallTarget callTarget;
    void vfunction11(int a, int b, unsigned flags);
};

// FUNCTION: 0x009653D0
void GFxSprite::vfunction11(int a, int b, unsigned flags) {
    if (flags & 2)
        callTarget.FUN_009DB0C0(b, flags);
    GFxASCharacter::FUN_0097BBE0(a, b, flags);
}
