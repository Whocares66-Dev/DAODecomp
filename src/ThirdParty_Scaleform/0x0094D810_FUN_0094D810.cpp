class GFxMovieRoot {
public:
    int pad[9];
    void* unk24;
    int FUN_0094D810();
};

// Returns the wrapped object's slot 3 result, or zero when it is absent.
// FUNCTION: 0x0094D810
int GFxMovieRoot::FUN_0094D810() {
    if (unk24) {
        typedef unsigned char (__thiscall *Method)(void*);
        return ((Method*)(*(void**)unk24))[3](unk24);
    }
    return 0;
}
