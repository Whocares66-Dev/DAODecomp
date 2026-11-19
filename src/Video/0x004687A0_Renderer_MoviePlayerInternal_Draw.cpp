namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

namespace Graphics {
void* __cdecl GetCurrentDriver();
}

class BinkVideo {
public:
    static void DrawFrame(void* drv, int a, void* b, void* c, float f1, float f2, float f3, float f4, float f5);
};

namespace Renderer {
class MoviePlayerInternal {
public:
    int pad0;
    void* field4;
    int mutexBuf[8];
    void* binkHandle;
    int field2C;
    float field30;
    float field34;
    float field38;
    float field3C;
    char pad1[0x45 - 0x40];
    bool flag45;
    char pad2[0x47 - 0x46];
    bool hidden;
    void Close();
    void Draw();
};
}

// FUNCTION: 0x004687A0
void Renderer::MoviePlayerInternal::Draw()
{
    Multithreading::ScopedLock lock(mutexBuf, true);
    if (hidden != 1) {
        void* drv = Graphics::GetCurrentDriver();
        field4 = drv;
        if (drv != 0) {
            ((void (__thiscall*)(void*, float, float, float, float))(*(int**)drv)[12])(drv, 0.0f, 0.0f, 0.0f, 1.0f);
            ((void (__thiscall*)(void*, int))(*(int**)field4)[11])(field4, 1);
            void* puVar1 = binkHandle;
            if (puVar1 != 0 && field2C != 0) {
                BinkVideo::DrawFrame(field4, field2C, *(void**)puVar1, *((void**)puVar1 + 1),
                                     field38, field3C, field30, field34, 1.0f);
            }
        }
        if (flag45 == false) {
            Close();
        }
    }
}
