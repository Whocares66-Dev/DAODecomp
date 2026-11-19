class D3DDriver {
public:
    class BehaviorOut {
    public:
        char pad0[0xc];
        unsigned flags;   // +0x0c
    };

    class DeviceCaps {
    public:
        char pad0[0x1c];
        unsigned caps;    // +0x1c
        char pad1[0xa4];
        unsigned swVertexCap;   // +0xc4
    };

    static void __stdcall ChooseBehaviorFlags(BehaviorOut* out, DeviceCaps* src);
};

// FUNCTION: 0x00865610
void __stdcall D3DDriver::ChooseBehaviorFlags(BehaviorOut* out, DeviceCaps* src)
{
    if ((src->caps & 0x10000) == 0 || src->swVertexCap < 0xfffe0101u)
        out->flags = 0x20;
    else
        out->flags = 0x40;
    if ((src->caps & 0x100000) != 0 && (out->flags & 0x20) != 0)
        out->flags |= 0x10;
}
