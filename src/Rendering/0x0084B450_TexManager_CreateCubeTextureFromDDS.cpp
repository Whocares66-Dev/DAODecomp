#include <string.h>
#include "Graphics/LockedRect.h"
#include "D3DDriver/D3DTextureCubeMap.h"

struct DDSCaps {
    int pad0;
    unsigned maxW, maxH;
};

struct Rect4 {
    unsigned left, top, right, bottom;
};

namespace Graphics {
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
	virtual void unkA0(); virtual void unkA4(); virtual DDSCaps* GetCaps();
	virtual void unkAC();
	virtual TextureCubeMap* CreateTextureCubeMap(unsigned edge, unsigned levels, unsigned usage, int format, unsigned pool);
};

}

namespace TexManager {
struct DDSHeader {
    unsigned magic, size, flags, height, width, pitch, depth, mipCount;
};

struct DDSFormat {
    int id, format, unk08, bpp;
    unsigned dstBpp;
};

Graphics::TextureCubeMap* CreateCubeTextureFromDDS(const DDSHeader* header, const void* data,
    Graphics::GraphicsDriver* device, const DDSFormat* format, unsigned pool);
}

// FUNCTION: 0x0084B450
Graphics::TextureCubeMap* TexManager::CreateCubeTextureFromDDS(const DDSHeader* header, const void* data,
    Graphics::GraphicsDriver* device, const DDSFormat* format, unsigned pool)
{
    unsigned levels = 1;
    if (header->flags & 0x20000) {
        levels = header->mipCount;
    }

    unsigned edge = header->width;
    if (edge > device->GetCaps()->maxW || edge > device->GetCaps()->maxH) {
        return 0;
    }
    Graphics::TextureCubeMap* texture = device->CreateTextureCubeMap(header->width, levels, 0, format->format, pool);
    if (!texture) {
        return 0;
    }

    const unsigned char* src = reinterpret_cast<const unsigned char*>(header) + 0x80;
    struct {
        Graphics::LockedRect locked;
        Rect4 rect;
    } region;
    unsigned face = 0;
    do {
        __assume(format->bpp > 0);
        int width = header->width;
        int height = header->height;
        int byteCount = height * width * format->bpp;
        for (unsigned level = 0; level < levels; ++level) {
            region.rect.top = 0;
            region.rect.left = 0;
            region.rect.bottom = height;
            region.rect.right = width;
            texture->LockFace(face, level, reinterpret_cast<unsigned>(&region.rect), reinterpret_cast<unsigned>(&region.locked), 0);

            unsigned char* dst = static_cast<unsigned char*>(region.locked.bits);
            if (format->id == 4) {
                unsigned dstOffset = 0;
                for (unsigned srcOffset = 0; srcOffset < static_cast<unsigned>(byteCount); srcOffset += format->bpp) {
                    memcpy(dst + dstOffset, src + srcOffset, 3);
                    dstOffset += format->dstBpp;
                }
            } else {
                memcpy(dst, src, byteCount);
            }
            texture->UnlockFace(face, level);
            src += byteCount;
            width = static_cast<unsigned>(width) >> 1;
            if (!width) width = 1;
            height = static_cast<unsigned>(height) >> 1;
            if (!height) height = 1;
            __assume(format->bpp > 0);
            byteCount = height * width * format->bpp;
        }
    } while (++face < 6);
    return texture;
}
