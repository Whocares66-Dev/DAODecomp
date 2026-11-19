// Candidate for 0x004D6BD0 BinkVideo::UnlockPlaneTextures.

typedef void (__thiscall *VFnUnlock)(void* self, int arg);

__forceinline void CallSlot58(void* obj)
{
    ((VFnUnlock)(*(void***)obj)[0x58 / 4])(obj, 0);
}

// FUNCTION: 0x004D6BD0
void __cdecl BinkVideo_UnlockPlaneTextures(void* frameBuffers, void* bink)
{
    unsigned char* base = (unsigned char*)frameBuffers;
    int i = 0;
    if (*(int*)(base + 0x20) > 0) {
        void** p = (void**)(base + 8);
        int* d = (int*)(base + 0x48);
        do {
            CallSlot58(p[-2]);
            d[-3] = 0;
            CallSlot58(p[-1]);
            d[0] = 0;
            CallSlot58(p[0]);
            d[3] = 0;
            if (p[1] != 0) {
                ((VFnUnlock)(*(void***)p[1])[0x58 / 4])(p[1], 0);
                d[6] = 0;
            }
            i = i + 1;
            p = p + 4;
            d = d + 12;
        } while (i < *(int*)(base + 0x20));
    }
}
