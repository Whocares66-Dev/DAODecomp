#include <windows.h>

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    int* device;
    int pad1[(0x12c - 0x104) / 4];
    int* parameterCopy;
    void SetScissorRect(const RECT* rect);
};
}

// FUNCTION: 0x008685D0
void D3DDriver::D3DGraphicsDriver::SetScissorRect(const RECT* rect)
{
    typedef void (__stdcall *SetScissorRectFn)(int* self, const RECT* r);
    SetScissorRectFn fn = (SetScissorRectFn)((*(int**)device)[75]);
    fn(device, rect);
}
