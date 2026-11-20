class GFxMovieRoot {
public:
    int pad[9];
    void* unk24;
    int FUN_0094D770();
};

// Returns the wrapped object's slot 74 result, or zero when it is absent.
// FUNCTION: 0x0094D770
int GFxMovieRoot::FUN_0094D770() {
    if (unk24) {
        typedef unsigned char (__thiscall *Method)(void*);
        return ((Method*)(*(void**)unk24))[74](unk24);
    }
    return 0;
}
