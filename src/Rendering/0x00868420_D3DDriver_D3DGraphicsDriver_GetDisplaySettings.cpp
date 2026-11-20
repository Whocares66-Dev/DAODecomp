#include <d3d9.h>

struct DisplaySettings {
    int width;
    int height;
    bool windowed;
};

struct D3DParameterCopy {
    int pad0[4];
    int width;   // +0x10
    int height;  // +0x14
};

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;            // +0x100
    int pad1[(0x12c - 0x104) / 4];
    D3DParameterCopy* parameterCopy;     // +0x12C
    bool windowed;                       // +0x130
    DisplaySettings GetDisplaySettings();
};
}

// FUNCTION: 0x00868420
DisplaySettings D3DDriver::D3DGraphicsDriver::GetDisplaySettings()
{
    DisplaySettings r;
    if (parameterCopy != 0) {
        r.width = parameterCopy->width;
        r.height = parameterCopy->height;
    } else {
        D3DDISPLAYMODE mode;
        device->GetDisplayMode(0, &mode);
        r.width = mode.Width;
        r.height = mode.Height;
    }
    r.windowed = windowed;
    return r;
}
