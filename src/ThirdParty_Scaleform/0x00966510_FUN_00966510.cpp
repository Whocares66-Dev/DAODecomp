struct GFxASCharacter {
    bool vfunction70(int*);
};
struct GFxSprite;
struct RefOps {
    void (__thiscall *addRef)(GFxSprite*);
    void (__fastcall *release)(GFxSprite*, int);
};
struct GFxSprite : GFxASCharacter {
    int unk0;
    int unk4;
    RefOps* unk8;
    char padC[0x1bc];
    unsigned char unk1C8;
    bool FUN_00966510(int*);
};
// Holds a reference while forwarding the event, and marks type 4 events.
// FUNCTION: 0x00966510
bool GFxSprite::FUN_00966510(int* event) {
    if (this) unk8->addRef(this);
    if (GFxASCharacter::vfunction70(event)) {
        if (*event == 4) unk1C8 |= 4;
        if (this) unk8->release(this, 0);
        return true;
    }
    if (this) unk8->release(this, 0);
    return false;
}
