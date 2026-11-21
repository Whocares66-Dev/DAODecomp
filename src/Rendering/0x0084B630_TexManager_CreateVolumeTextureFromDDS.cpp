#include <string.h>
#include "D3DDriver/D3DTextureVolume.h"

namespace Graphics {

struct LockedBox {
    LockedBox();
    int rowPitch;
    int slicePitch;
    void* bits;
};

class GraphicsDriver {
public:
	virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
	virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
	virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
	virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
	virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
	virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
	virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
	virtual void unk70(); virtual void unk74(); virtual void unk78(); virtual void unk7C();
	virtual void unk80(); virtual void unk84(); virtual void unk88(); virtual void unk8C();
	virtual void unk90(); virtual void unk94(); virtual void unk98(); virtual void unk9C();
	virtual void unkA0(); virtual void unkA4();
	virtual int* GetCaps();
	virtual void unkAC(); virtual void unkB0();
	virtual TextureVolume* CreateVolumeTexture(int w, int h, int d, int levels, int usage, int format);
};

}

namespace TexManager {

struct DDSHeader {
    unsigned magic, size, flags, height, width, pitch, depth, mipCount;
};

struct DDSFormat {
    int id, format, unk08;
    unsigned bpp, dstBpp;
};

Graphics::TextureVolume* CreateVolumeTextureFallback(const DDSHeader* header, const void* data,
    Graphics::GraphicsDriver* device, const DDSFormat* format, int arg5);

Graphics::TextureVolume* CreateVolumeTextureFromDDS(const DDSHeader* header, const void* data,
    Graphics::GraphicsDriver* device, const DDSFormat* format, int arg5);

}

// FUNCTION: 0x0084B630
Graphics::TextureVolume* TexManager::CreateVolumeTextureFromDDS(const DDSHeader* header, const void* data,
    Graphics::GraphicsDriver* volatile device, const DDSFormat* format, int arg5)
{
    unsigned width = header->width;
    unsigned height = header->height;
    unsigned depth = header->depth;
    unsigned levels = 1;
    if (header->flags & 0x20000) {
        levels = header->mipCount;
    }
    unsigned maxExtent = device->GetCaps()[3];
    if (width > maxExtent || height > maxExtent || depth > maxExtent) {
        return CreateVolumeTextureFallback(header, data, device, format, arg5);
    }

    unsigned byteCount = depth * height * width * format->dstBpp;
    Graphics::TextureVolume* created = const_cast<Graphics::GraphicsDriver*&>(device)->CreateVolumeTexture(
        width, height, depth, levels, 0, format->format);
    Graphics::TextureVolume* volatile texture = created;
    if (!created) {
        return 0;
    }

    const unsigned char* src = reinterpret_cast<const unsigned char*>(header) + 0x80;
    device = 0;
    unsigned nextLevel = 0;
    if (nextLevel < levels) {
        do {
            D3DBOX box;
            box.Left = 0;
            box.Top = 0;
            box.Front = 0;
            box.Right = width;
            box.Bottom = height;
            box.Back = depth;
            Graphics::LockedBox locked;
            texture->Lock(reinterpret_cast<unsigned>(const_cast<Graphics::GraphicsDriver*&>(device)), &box, &locked, 0);
            memcpy(locked.bits, src, byteCount);
            texture->Unlock(reinterpret_cast<unsigned>(const_cast<Graphics::GraphicsDriver*&>(device)));

            unsigned halfWidth = width >> 1;
            if (halfWidth) {
                width = halfWidth;
            } else {
                width = 1;
            }
            height >>= 1;
            if (!height) height = 1;
            depth >>= 1;
            if (!depth) depth = 1;
            src += byteCount;
            byteCount = depth * height * width * format->dstBpp;
            nextLevel = reinterpret_cast<unsigned>(device) + 1;
            device = reinterpret_cast<Graphics::GraphicsDriver*>(nextLevel);
        } while (nextLevel < levels);
        return texture;
    }
    return created;
}
