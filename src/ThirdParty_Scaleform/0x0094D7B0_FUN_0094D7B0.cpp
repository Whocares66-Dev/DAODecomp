class GFxMovieRoot {
public:
    int pad0[9];
    void* unk24;
    void FUN_0094D7B0(void* arg);
};

// Forwards the argument to virtual slot 0x10c of the object at offset 0x24, if present.
// FUNCTION: 0x0094D7B0
void GFxMovieRoot::FUN_0094D7B0(void* arg)
{
    if (unk24)
        (*(void (__thiscall ***)(void*, void*))unk24)[0x10c / 4](unk24, arg);
}
