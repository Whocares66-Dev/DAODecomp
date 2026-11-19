// Candidate for 0x004D68D0 BinkVideo::DestroyPlaneTextures.

typedef void (__thiscall *VFnRelease)(void* self, int arg);

__forceinline void CallSlotC4(void* obj, int arg)
{
    ((VFnRelease)(*(void***)obj)[0xc4 / 4])(obj, arg);
}

// FUNCTION: 0x004D68D0
void __cdecl BinkVideo_DestroyPlaneTextures(void* bink, int* frameBuffers)
{
    int* entries[2];
    entries[0] = frameBuffers;
    entries[1] = frameBuffers + 4;
    for (unsigned i = 0; i < 2; ++i) {
        int* p = entries[i];
        if (p[0] != 0) {
            CallSlotC4(bink, p[0]);
        }
        if (p[1] != 0) {
            CallSlotC4(bink, p[1]);
        }
        if (p[2] != 0) {
            CallSlotC4(bink, p[2]);
        }
        if (p[3] != 0) {
            CallSlotC4(bink, p[3]);
        }
    }
}
