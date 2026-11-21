#include <d3d9.h>
namespace D3DDriver {
class D3DGraphicsDriver {
public:
 int pad0[0x100/4];
 IDirect3DDevice9* device;
 int pad1[(0x1a4-0x104)/4];
 unsigned int unsupportedFilterFlags;
 volatile unsigned int unsupportedFilterFlags2;
 void QueryTextureFilterSupport();
};
}
// FUNCTION: 0x0086B560
void D3DDriver::D3DGraphicsDriver::QueryTextureFilterSupport() {
 if (device) {
 D3DCAPS9 caps;
 (*(IDirect3DDevice9* volatile*)&device)->GetDeviceCaps(&caps);
 unsigned int f = caps.TextureFilterCaps;
 if (!(f & 0x2000000)) unsupportedFilterFlags |= 2;
 if (!(f & 0x4000000)) unsupportedFilterFlags |= 4;
 unsigned int b10 = 0x10, b20 = 0x20;
 if (!(f & 0x200)) unsupportedFilterFlags |= b10;
 if (!(f & 0x400)) unsupportedFilterFlags |= b20;
 if (!(f & 0x20000)) unsupportedFilterFlags |= 0x80;
 unsupportedFilterFlags |= 0x100;
 unsupportedFilterFlags2 |= 8;
 unsupportedFilterFlags2 |= b10;
 unsupportedFilterFlags2 |= b20;
 }
}

