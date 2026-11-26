#include <string.h>
#include "D3DDriver/D3DTextureVolume.h"

namespace TexManager {

class PendingLoads {
public:
    void WaitAndClear();
};

class TextureManager {
public:
    int pad0[0xa4 / 4];
    PendingLoads* pendingLoads;
    void FlushPendingLoads();
};

}

namespace TexManager {

class TextureSizeQuery {
public:
    virtual void Reset();
    virtual void QuerySize(int* a, int* b);
};

class Texture {
public:
    int unk0;
    TextureSizeQuery query;
};

class TexturePool {
public:
    void DestroyAll();
    void PreallocateTextures();
    bool Initialize(int arg);
    void SubtractTextureSize(Texture* texture);
    char pad0[0x64];
    int unk64;
    int pooledBytes;
};
}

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

namespace TexManager {
namespace DDS {
bool IsVolume(const unsigned char* ddsHeader);
bool IsCubeMap(const unsigned int* caps);
}

void* __cdecl CreateCompressedTexture2DFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int keepSmallMips);
void* __cdecl CreateCompressedVolumeTextureFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int arg5);
void* __cdecl CreateCompressedCubeTextureFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int keepSmallMips);

void* __cdecl CreateCompressedTextureFromDDS(void* dds, unsigned int a2, unsigned int a3, void* formatInfo, unsigned int a4);
}

bool __cdecl TexManager::DDS::IsVolume(const unsigned char* ddsHeader)
{
    const unsigned int* p = (const unsigned int*)ddsHeader;
    if ((p[0x70 / 4] & 0x200000) != 0 && p[0x18 / 4] > 0) {
        if (p[0x18 / 4] == 1) return false;
        return true;
    }
    return false;
}
bool __cdecl TexManager::DDS::IsCubeMap(const unsigned int* caps)
{
    if ((caps[0] & 8) != 0) {
        unsigned int f = caps[1];
        if ((f & 0x200) && (f & 0x400) && (f & 0x800) && (f & 0x1000) && (f & 0x2000) && (f & 0x4000) && (f & 0x8000)) return true;
    }
    return false;
}

void __cdecl operator delete(void*);

namespace TexManager {
struct TGAHdr {
    int pad0[3];
    unsigned short width;
    unsigned short height;
};
struct TGAFmt {
    int srcBpp;
    int dstBpp;
};
namespace TGA {
void* __cdecl DecodeRLE(const void* pixels, const void* header, const void* format);
}
}

// From src/Rendering/0x00844F60_TexManager_TextureManager_FlushPendingLoads.cpp
// FUNCTION: 0x00844F60
void TexManager::TextureManager::FlushPendingLoads() {
    this->pendingLoads->WaitAndClear();
}

// From src/Rendering/0x008477F0_TexManager_TexturePool_SubtractTextureSize.cpp
// FUNCTION: 0x008477F0
void TexManager::TexturePool::SubtractTextureSize(TexManager::Texture* texture)
{
    int a = 0;
    int b = 0;
    texture->query.QuerySize(&a, &b);
    unk64 -= a;
    pooledBytes -= b;
}

// From src/Rendering/0x0084B630_TexManager_CreateVolumeTextureFromDDS.cpp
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

// From src/Rendering/0x0084BF60_TexManager_CreateCompressedTextureFromDDS.cpp
// FUNCTION: 0x0084BF60
void* __cdecl TexManager::CreateCompressedTextureFromDDS(void* dds, unsigned int a2, unsigned int a3, void* formatInfo, unsigned int a4)
{
    bool isVolume = TexManager::DDS::IsVolume((const unsigned char*)dds);
    if (TexManager::DDS::IsCubeMap((const unsigned int*)((char*)dds + 0x6c))) {
        return TexManager::CreateCompressedCubeTextureFromDDS(dds, (void*)a2, (void*)a3, formatInfo, (int)a4);
    }
    if (isVolume) {
        return TexManager::CreateCompressedVolumeTextureFromDDS(dds, (void*)a2, (void*)a3, formatInfo, (int)a4);
    }
    return TexManager::CreateCompressedTexture2DFromDDS(dds, (void*)a2, (void*)a3, formatInfo, (int)a4);
}

// From src/Rendering/0x0084C220_TexManager_TGA_DecodeRLE.cpp
// FUNCTION: 0x0084C220
namespace TexManager {
void* __cdecl TGA::DecodeRLE(const void* pixels, const void* header, const void* format)
{
    const unsigned char* src = (const unsigned char*)pixels;
    const TGAHdr* h = (const TGAHdr*)header;
    const TGAFmt* f = (const TGAFmt*)format;
    unsigned size = (unsigned)h->height * (unsigned)h->width * (unsigned)f->dstBpp;
    int pad = f->dstBpp - f->srcBpp;
    unsigned char* p = (unsigned char*)::operator new(size);
    unsigned out = 0;
    if (p != 0) {
    unsigned pos = 0;
    unsigned char* dst = (unsigned char*)::operator new(f->srcBpp);
    do {
        unsigned char bVar2 = src[pos];
        pos++;
        if (bVar2 < 0x80) {
            bVar2 = bVar2 + 1;
            unsigned uVar3 = (unsigned)bVar2;
            if ((unsigned)f->dstBpp * uVar3 + out > size) {
                operator delete(dst);
                operator delete(p);
                return 0;
            }
            if (pad == 0) {
                memcpy(p + out, src + pos, (size_t)f->srcBpp * uVar3);
                out = out + f->srcBpp * uVar3;
                pos = pos + f->srcBpp * uVar3;
            } else {
                for (unsigned short i = 0; i < (unsigned short)bVar2; ++i) {
                        memcpy(p + out, src + pos, (size_t)f->srcBpp);
                        memset(p + f->srcBpp + out, 0xff, (size_t)pad);
                        out = out + f->dstBpp;
                        pos = pos + f->srcBpp;

                }
            }
        } else {
            bVar2 = bVar2 + 0x81;
            if ((unsigned)bVar2 * (unsigned)f->dstBpp + out > size) {
                operator delete(dst);
                operator delete(p);
                return 0;
            }
            memcpy(dst, src + pos, (size_t)f->srcBpp);
            pos = pos + f->srcBpp;
            if (f->srcBpp == 3) {
                for (unsigned short i = 0; i < (unsigned short)bVar2; ++i) {
                        p[out] = dst[0];
                        p[out + 1] = dst[1];
                        p[out + 2] = dst[2];
                        p[out + 3] = 0xff;
                        out = out + 4;

                }
            } else {
                for (unsigned short i = 0; i < (unsigned short)bVar2; ++i) {
                        p[out] = dst[0];
                        p[out + 1] = dst[1];
                        p[out + 2] = dst[2];
                        p[out + 3] = dst[3];
                        out = out + 4;

                }
            }
        }
    } while (out < size);
    operator delete(dst);
    return p;
    }
    return 0;
}
}
