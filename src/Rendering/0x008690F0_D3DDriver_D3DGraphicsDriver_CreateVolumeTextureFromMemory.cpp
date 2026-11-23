#include <windows.h>
#include <new>

#include <d3d9.h>
#include "D3DDriver/D3DTextureVolume.h"  // verified class header (tools/adopt.py)

extern "C" HRESULT WINAPI D3DXCreateVolumeTextureFromFileInMemoryEx(
    IDirect3DDevice9* dev, LPCVOID data, UINT dataSize, UINT w, UINT h, UINT d, UINT mips,
    DWORD usage, D3DFORMAT fmt, D3DPOOL pool, DWORD filter, DWORD mipFilter, DWORD colorKey,
    void* srcInfo, PALETTEENTRY* palette, IDirect3DVolumeTexture9** texture);


namespace Stub { void SetDword_0x10(); }

namespace D3DDriver {

class D3DGraphicsDriver;
class D3DGraphicsDriver {
public:
    static D3DFORMAT s_formatToD3D[42];
    static unsigned int s_formatElementSize[42];
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual D3DTextureVolume* CreateVolumeTextureFromMemory(unsigned width, unsigned height, unsigned depth, unsigned mips, unsigned int flags, int formatIndex, const void* data, unsigned int dataSize);
    int pad0[(0x100 - 4) / 4];
    IDirect3DDevice9* device;  // +0x100
};

}



// FUNCTION: 0x008690F0
D3DDriver::D3DTextureVolume* D3DDriver::D3DGraphicsDriver::CreateVolumeTextureFromMemory(unsigned width, unsigned height, unsigned depth, unsigned mips, unsigned int flags, int formatIndex, const void* data, unsigned int dataSize)
{
    IDirect3DVolumeTexture9* tex;
    unsigned upper = ((flags & 1) ? D3DUSAGE_DYNAMIC : 0) | ((flags & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    upper |= ((flags & 2) ? D3DUSAGE_WRITEONLY : 0);
    D3DFORMAT d3dFmt = s_formatToD3D[formatIndex];
    unsigned target = ((flags & 8) ? D3DUSAGE_RENDERTARGET : 0);
    unsigned usage = target | upper;
    D3DXCreateVolumeTextureFromFileInMemoryEx(device, data, dataSize, width, height, depth, mips,
        flags, d3dFmt, D3DPOOL_MANAGED, 0xffffffff, 0xffffffff, usage,
        0, 0, &tex);
    unsigned elemSize = s_formatElementSize[formatIndex];
    int fmt = formatIndex;
    D3DTextureVolume* obj = new D3DTextureVolume(tex, width, height, depth, mips, d3dFmt, elemSize, reinterpret_cast<D3DDriver::D3DGraphicsDriver*>(this));
    // The folded setter uses thiscall and writes the format index at +0x10.
    typedef void (__thiscall *SetFormatFn)(Graphics::TextureInternal*, int);
    reinterpret_cast<SetFormatFn>(&Stub::SetDword_0x10)(obj, fmt);
    return obj;
}
