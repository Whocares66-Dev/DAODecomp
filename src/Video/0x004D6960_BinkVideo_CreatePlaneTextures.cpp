// Candidate for 0x004D6960 BinkVideo::CreatePlaneTextures.

typedef int (__thiscall *VFnCreate)(void* self, int a, int b, int c, int d, int e, int f);

// FUNCTION: 0x004D6960
int __cdecl BinkVideo_CreatePlaneTextures(void* device, void* frameBuffers)
{
    unsigned char* base = (unsigned char*)frameBuffers;
    frameBuffers = (void*)0;
    if (*(int*)(base + 0x20) > 0) {
        int* e = (int*)(base + 8);
        int* f = (int*)(base + 0x44);
        do {
            e[-2] = 0;
            e[0] = 0;
            e[-1] = 0;
            e[1] = 0;
            if (f[-3] != 0) {
                e[-2] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x24), *(int*)(base + 0x28), 1, 1, 0xc, 1);
            }
            if (f[0] != 0) {
                e[-1] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x2c), *(int*)(base + 0x30), 1, 1, 0xc, 1);
            }
            if (f[3] != 0) {
                e[0] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x2c), *(int*)(base + 0x30), 1, 1, 0xc, 1);
            }
            if (f[6] != 0) {
                e[1] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x24), *(int*)(base + 0x28), 1, 1, 0xc, 1);
            }
            frameBuffers = (void*)((int)frameBuffers + 1);
            e = e + 4;
            f = f + 12;
        } while ((int)frameBuffers < *(int*)(base + 0x20));
    }
    return true;
}
