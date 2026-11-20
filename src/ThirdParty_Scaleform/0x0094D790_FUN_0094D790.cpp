struct GFxSharedStateData;

class GFxMovieRoot {
public:
    int pad0[9];
    GFxSharedStateData* sharedStateData;
    void FUN_0094D790(void* arg);
};

// Forwards the argument to virtual slot 0x108 of the shared state, if present.
// FUNCTION: 0x0094D790
void GFxMovieRoot::FUN_0094D790(void* arg)
{
    if (sharedStateData)
        (*(void (__thiscall ***)(GFxSharedStateData*, void*))sharedStateData)[0x108 / 4](sharedStateData, arg);
}
