class LocString {
public:
    unsigned char EnsureResolved();
    void Resolve();
    unsigned char unk0;
    char pad0[0x24];
    unsigned char hasText;
};

// FUNCTION: 0x004D1E90
unsigned char LocString::EnsureResolved()
{
    if (unk0 == 0) {
        Resolve();
    }
    return hasText;
}
