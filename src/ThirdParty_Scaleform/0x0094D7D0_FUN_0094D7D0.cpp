struct GFxSharedStateData
{
    int pad0[0x2c];
    int unkB0;
};

class GFxMovieRoot
{
public:
    char pad0[0x24];
    GFxSharedStateData* sharedStateData;

    int FUN_0094D7D0();
};

// Returns one when the shared-state pointer is null, otherwise its field at +0xB0.
// FUNCTION: 0x0094D7D0
int GFxMovieRoot::FUN_0094D7D0()
{
    GFxSharedStateData* state = sharedStateData;
    if (state == 0)
        return 1;
    return state->unkB0;
}
