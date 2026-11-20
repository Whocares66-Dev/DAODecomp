#include <windows.h>
#include <d3d9.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
};
}

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DTextureVolume {
public:
    D3DTextureVolume(IDirect3DVolumeTexture9* tex, unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, D3DFORMAT d3dFmt, unsigned int elemSize, D3DGraphicsDriver* gd);
    void SetDword_0x10(int v);
    int pad0[0x54 / 4];
};

class D3DGraphicsDriver : public Graphics::GraphicsDriver {
public:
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
    virtual D3DTextureVolume* CreateVolumeTexture(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usage, int format);
    int pad0[0xfc / 4];
    IDirect3DDevice9* device;  // +0x100
    static D3DFORMAT s_formatToD3D[42];
    static unsigned int s_formatElementSize[42];
};

}

// FUNCTION: 0x008694D0
D3DDriver::D3DTextureVolume* D3DDriver::D3DGraphicsDriver::CreateVolumeTexture(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usage, int format)
{
    IDirect3DVolumeTexture9* d3dTex;
    D3DFORMAT d3dFmt = s_formatToD3D[format];
    unsigned int a = ((usage & 1) ? D3DUSAGE_DYNAMIC : 0) | ((usage & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    a |= (usage & 2) ? D3DUSAGE_WRITEONLY : 0;
    unsigned int b = (usage & 8) ? D3DUSAGE_RENDERTARGET : 0;
    unsigned int bits = b | a;
    device->CreateVolumeTexture(width, height, depth, levels, bits, d3dFmt, D3DPOOL_MANAGED, &d3dTex, 0);
    usage = s_formatElementSize[format];
    D3DTextureVolume* obj = new D3DTextureVolume(d3dTex, width, height, depth, levels, d3dFmt, usage, this);
    obj->SetDword_0x10(format);
    return obj;
}
