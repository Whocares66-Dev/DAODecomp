// Candidate for 0x004D6A50 BinkVideo::LockPlaneTextures.

namespace Graphics {
class LockedRect {
public:
    LockedRect();
    int pitch;
    void* bits;
};
}

struct RectI {
    int left;
    int top;
    int right;
    int bottom;
};

typedef int (__thiscall *VFnGet)(void* self);
typedef void (__thiscall *VFnLock)(void* self, int level, RectI* rc, Graphics::LockedRect* lr, int flags);

// FUNCTION: 0x004D6A50
void __cdecl BinkVideo_LockPlaneTextures(void* bink)
{
    unsigned char* base = (unsigned char*)bink;
    int cur = *(int*)(base + 0x34);
    Graphics::LockedRect lr;
    RectI rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 0;
    rc.bottom = 0;
    int i = 0;
    if (0 < *(int*)(base + 0x20)) {
        void** e = (void**)(base + 8);
        int* o = (int*)(base + 0x40);
        do {
            int flags = (i != cur) ? 2 : 0;
            rc.right = ((VFnGet)(*(void***)e[-2])[0x10 / 4])(e[-2]);
            rc.bottom = ((VFnGet)(*(void***)e[-2])[0x14 / 4])(e[-2]);
            ((VFnLock)(*(void***)e[-2])[0x54 / 4])(e[-2], 0, &rc, &lr, flags);
            o[-1] = (int)lr.bits;
            o[0] = lr.pitch;

            rc.right = ((VFnGet)(*(void***)e[-1])[0x10 / 4])(e[-1]);
            rc.bottom = ((VFnGet)(*(void***)e[-1])[0x14 / 4])(e[-1]);
            ((VFnLock)(*(void***)e[-1])[0x54 / 4])(e[-1], 0, &rc, &lr, flags);
            o[2] = (int)lr.bits;
            o[3] = lr.pitch;

            rc.right = ((VFnGet)(*(void***)e[0])[0x10 / 4])(e[0]);
            rc.bottom = ((VFnGet)(*(void***)e[0])[0x14 / 4])(e[0]);
            ((VFnLock)(*(void***)e[0])[0x54 / 4])(e[0], 0, &rc, &lr, flags);
            o[5] = (int)lr.bits;
            o[6] = lr.pitch;

            if (e[1] != 0) {
                rc.right = ((VFnGet)(*(void***)e[1])[0x10 / 4])(e[1]);
                rc.bottom = ((VFnGet)(*(void***)e[1])[0x14 / 4])(e[1]);
                ((VFnLock)(*(void***)e[1])[0x54 / 4])(e[1], 0, &rc, &lr, flags);
                o[8] = (int)lr.bits;
                o[9] = lr.pitch;
            }
            ++i;
            e += 4;
            o += 12;
        } while (i < *(int*)(base + 0x20));
    }
}
