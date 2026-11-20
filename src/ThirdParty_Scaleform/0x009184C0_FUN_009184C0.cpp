class GFxMovieDefImpl {
public:
    char pad0[0x1c];
    struct {
        char pad0[0x10];
        void* unk10;
    } *unk1C;
    void FUN_009184C0();
};

// Forwards to slot 9 of the object held at offset 0x10.
// FUNCTION: 0x009184C0
void GFxMovieDefImpl::FUN_009184C0()
{
    void* object = unk1C->unk10;
    ((void (__thiscall **)(void*))*(void**)object)[9](object);
}
