class GFxGenericCharacter {
public:
    char pad0[0x6c];
    void* unk6C;
    void FUN_0097B680(int, unsigned char);
};
// Forwards the arguments and this character to the object at offset 0x6c.
// FUNCTION: 0x0097B680
void GFxGenericCharacter::FUN_0097B680(int a, unsigned char b) {
    typedef void (__thiscall *Fn)(void*, int, int, GFxGenericCharacter*);
    void* p = unk6C;
    (*(Fn***) &p)[0][4](p, a, b & 0xffffff01, this);
}
