class GFxASCharacter {
    char pad0[0x90];
    void (__cdecl *unk90)(void*);
    void* unk94;
public:
    void FUN_0091FD40();
};

// Calls the callback at +0x90 with its associated argument when present.
// FUNCTION: 0x0091FD40
void GFxASCharacter::FUN_0091FD40()
{
    if (unk90)
        unk90(unk94);
}
