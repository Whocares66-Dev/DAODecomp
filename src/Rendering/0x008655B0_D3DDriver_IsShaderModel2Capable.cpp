class D3DDriver {
public:
    struct Adapter {
        int field0;                 // +0x00
        int field4;                 // +0x04
        char pad8[0xbc];            // +0x08
        unsigned vsVersion;         // +0xc4
        char padc8[4];              // +0xc8
        unsigned psVersion;         // +0xcc
        char padd0[0x48];           // +0xd0
        int field118;               // +0x118
    };

    struct Interface {
        void** vtbl;
    };

    static bool __stdcall IsShaderModel2Capable(Interface* d3d, Adapter* a2, int a3, int a4, int a5);
};

typedef int (__stdcall *CheckDeviceFormatFn)(void* self, int a, int b, int c, unsigned d, int e, int f);

// FUNCTION: 0x008655B0
bool __stdcall D3DDriver::IsShaderModel2Capable(Interface* d3d, Adapter* a2, int a3, int a4, int a5)
{
    if (a2->vsVersion < 0xfffe0200)
        return false;
    if (a2->psVersion < 0xffff0200)
        return false;
    if (a2->field118 < 0x80)
        return false;
    ((CheckDeviceFormatFn)d3d->vtbl[10])(d3d, a2->field4, a2->field0, a3, 0x80000, 3, a4);
    return true;
}
