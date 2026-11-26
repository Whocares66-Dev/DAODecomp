#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include "Graphics/LockedRect.h"
#include "D3DDriver/D3DTextureCubeMap.h"

extern ECBase::ECString g_gpuMemoryOverTextureName;

namespace TexManager {

class TextureManager {
public:
    int pad0[0xa8 / 4];
    unsigned char unkA8;
    unsigned char flagA9;
    void SetFlag_0xA9(unsigned char flag, const wchar_t* name);
};

}

namespace TexManager {

class TextureSizeProvider {
public:
    virtual void Unused0();
    virtual void GetSizes(int* a, int* b);
};

class Texture {
public:
    int unk0;
    TextureSizeProvider provider;
};

class TexturePool {
public:
    void DestroyAll();
    void PreallocateTextures();
    bool Initialize(int arg);
    void AddTextureSize(Texture* texture);

    int pad0[0x19];
    int unk64;
    int pooledBytes;
};

}

namespace TexManager {
class TextureShape {
public:
	int a;
	int b;
	int c;
	int d;
	int e;
	int operator<(const TextureShape& other) const;
};
}

using namespace TexManager;

namespace TexManager {
namespace DDS {
bool IsDXT1(const void* ddspf);
bool IsDXT3(const void* ddspf);
bool IsDXT5(const void* ddspf);
bool IsATI2(const void* ddspf);
bool IsA8R8G8B8(const void* ddspf);
bool IsR8G8B8(const void* ddspf);
bool IsX8R8G8B8(const void* ddspf);
bool IsA4R4G4B4(const void* ddspf);
bool IsFloatFourCC(const void* ddspf);
bool IsL8(const void* ddspf);
unsigned int* GetFormatInfo(const void* header);
}
}

extern unsigned int DAT_00b2b3e0;

namespace TexManager {
__declspec(noinline) bool __cdecl DDS::IsDXT1(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x31545844)
        return true;
    return false;
}
__declspec(noinline) bool __cdecl DDS::IsDXT3(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const unsigned int*)(p + 8) == 0x33545844)
        return true;
    return false;
}
__declspec(noinline) bool __cdecl DDS::IsDXT5(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 1; }
__declspec(noinline) bool __cdecl DDS::IsATI2(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 2; }
__declspec(noinline) bool __cdecl DDS::IsA8R8G8B8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 3; }
__declspec(noinline) bool __cdecl DDS::IsR8G8B8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 4; }
__declspec(noinline) bool __cdecl DDS::IsX8R8G8B8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 5; }
__declspec(noinline) bool __cdecl DDS::IsA4R4G4B4(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 6; }
__declspec(noinline) bool __cdecl DDS::IsFloatFourCC(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 7; }
__declspec(noinline) bool __cdecl DDS::IsL8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 8; }
}

namespace TexManager {
unsigned int LargestPowerOfTwoBelow(unsigned int n);
}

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

namespace TexManager {
namespace DDS {
bool IsVolume(const unsigned char* ddsHeader);
bool IsCubeMap(const unsigned int* caps);
}

void* __cdecl CreateTexture2DFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int keepSmallMips);
void* __cdecl CreateVolumeTextureFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int arg5);
void* __cdecl CreateCubeTextureFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int keepSmallMips);

void* __cdecl CreateTextureFromDDS(void* dds, unsigned int a2, unsigned int a3, void* formatInfo, unsigned int a4);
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

namespace TexManager {
namespace TGA {
bool __cdecl IsRLETrueColor(const void* header);
}
}

struct TGAHdr {
    int pad0[3];
    unsigned short width;
    unsigned short height;
    unsigned char bpp;
    unsigned char desc;
};
struct TGAFmt {
    int srcBpp;
    int dstBpp;
};

namespace TexManager {
namespace TGA {
bool __cdecl IsRLETrueColor(const void* header);
void* __cdecl DecodeUncompressed(const void* pixels, const TGAHdr* header, const TGAFmt* format);
}
}

namespace TexManager {
namespace TGA {
bool __cdecl IsRLETrueColor(const void* header);
bool __cdecl Is24BitTrueColor(const void* header);
}
}

namespace TexManager {
namespace TGA {
bool __cdecl IsRLETrueColor(const void* header);
bool __cdecl Is24BitTrueColor(const void* header);
bool __cdecl Is32BitTrueColor(const void* header);
const void* __cdecl GetFormatInfo(const void* header);
}
}

namespace TexManager {
namespace TGA {
bool __cdecl Is24BitTrueColor(const void* header);
bool __cdecl Is32BitTrueColor(const void* header);
const void* __cdecl GetFormatInfo(const void* header);
}
}

extern int DAT_00b2b4c0;

// From src/Rendering/0x00844F40_TexManager_TextureManager_SetFlag_0xA9.cpp
// FUNCTION: 0x00844F40
void TexManager::TextureManager::SetFlag_0xA9(unsigned char flag, const wchar_t* name) {
    this->flagA9 = flag;
    if (name != 0) {
        g_gpuMemoryOverTextureName.Assign(name);
    }
}

// From src/Rendering/0x008477B0_TexManager_TexturePool_AddTextureSize.cpp
// FUNCTION: 0x008477B0
void TexManager::TexturePool::AddTextureSize(Texture* texture)
{
    int a = 0;
    int b = 0;
    texture->provider.GetSizes(&a, &b);
    unk64 += a;
    pooledBytes += b;
}

// From src/Rendering/0x00847870_TexManager_TextureShape_operator.cpp
// FUNCTION: 0x00847870
int TextureShape::operator<(const TextureShape& other) const
{
	if (a < other.a ||
		(a == other.a && b < other.b) ||
		(a == other.a && b == other.b && c < other.c) ||
		(a == other.a && b == other.b && c == other.c && d < other.d) ||
		(a == other.a && b == other.b && c == other.c && d == other.d && e < other.e))
		return true;
	return false;
}

// From src/Rendering/0x0084B0E0_TexManager_DDS_GetFormatInfo.cpp
// FUNCTION: 0x0084B0E0
namespace TexManager {
unsigned int* __cdecl DDS::GetFormatInfo(const void* pixelFormat)
{
    if (IsDXT1(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0;
    }
    if (IsDXT3(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 5;
    }
    if (IsDXT5(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 10;
    }
    if (IsATI2(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 15;
    }
    if (IsA8R8G8B8(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 20;
    }
    if (IsR8G8B8(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 25;
    }
    if (IsX8R8G8B8(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 30;
    }
    if (IsA4R4G4B4(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 35;
    }
    if (IsFloatFourCC(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 40;
    }
    unsigned int mask = IsL8(pixelFormat) ? 0xffffffffu : 0u;
    return (unsigned int*)(mask & (unsigned int)((unsigned int*)&DAT_00b2b3e0 + 45));
}
}

// From src/Rendering/0x0084B1B0_TexManager_LargestPowerOfTwoBelow.cpp
// FUNCTION: 0x0084B1B0
unsigned int TexManager::LargestPowerOfTwoBelow(unsigned int n)
{
    unsigned int uVar1 = 1;
    unsigned int uVar2 = 2;
    if (uVar2 >= n) {
        return uVar1;
    }
    do {
        uVar2 = uVar2 * 2;
        uVar1 = uVar1 * 2;
    } while (uVar2 < n);
    return uVar1;
}

// From src/Rendering/0x0084B450_TexManager_CreateCubeTextureFromDDS.cpp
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

// From src/Rendering/0x0084B7C0_TexManager_CreateUncompressedTextureFromDDS.cpp
// FUNCTION: 0x0084B7C0
void* __cdecl TexManager::CreateTextureFromDDS(void* dds, unsigned int a2, unsigned int a3, void* formatInfo, unsigned int a4)
{
    bool isVolume = TexManager::DDS::IsVolume((const unsigned char*)dds);
    if (TexManager::DDS::IsCubeMap((const unsigned int*)((char*)dds + 0x6c))) {
        return TexManager::CreateCubeTextureFromDDS(dds, (void*)a2, (void*)a3, formatInfo, (int)a4);
    }
    if (isVolume) {
        return TexManager::CreateVolumeTextureFromDDS(dds, (void*)a2, (void*)a3, formatInfo, (int)a4);
    }
    return TexManager::CreateTexture2DFromDDS(dds, (void*)a2, (void*)a3, formatInfo, (int)a4);
}

// From src/Rendering/0x0084C010_TexManager_TGA_IsRLETrueColor.cpp
// FUNCTION: 0x0084C010
namespace TexManager {
bool __cdecl TGA::IsRLETrueColor(const void* header)
{
    unsigned char local[12] = {0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (memcmp(local, header, 12) == 0)
        return true;
    return false;
}
}

// From src/Rendering/0x0084C0F0_TexManager_TGA_DecodeUncompressed.cpp
// FUNCTION: 0x0084C0F0
namespace TexManager {
void* __cdecl TGA::DecodeUncompressed(const void* pixels, const TGAHdr* header, const TGAFmt* format)
{
    unsigned row, col, srow, w, ht, srcBpp, dstBpp;
    unsigned char* d;
    const unsigned char* s;
    unsigned size = header->width * header->height * format->dstBpp;
    unsigned pad = format->dstBpp - format->srcBpp;
    bool flip = (header->desc & 0x20) == 0;
    unsigned char* dst = (unsigned char*)::operator new(size);
    if (pad == 0 && !flip) {
        memcpy(dst, pixels, header->width * header->height * format->srcBpp);
        return dst;
    }
    d = dst;
    srcBpp = format->srcBpp;
    dstBpp = format->dstBpp;
    w = header->width;
    ht = header->height;
    for (row = 0; row < ht; ++row) {
        srow = flip ? (ht - row - 1) : row;
        s = (const unsigned char*)pixels + w * srow * srcBpp;
        for (col = 0; col < header->width; ++col) {
            memcpy(d, s, srcBpp);
            if (pad > 0) {
                memset(srcBpp + d,0xff, pad);
            }
            d += dstBpp;
            s += srcBpp;
        }
    }
    return dst;
}
}

// From src/Rendering/0x0084C430_TexManager_TGA_Is24BitTrueColor.cpp
// FUNCTION: 0x0084C430
namespace TexManager {
bool __cdecl TGA::Is24BitTrueColor(const void* header)
{
    if (IsRLETrueColor(header) || ((const unsigned char*)header)[2] == 2) {
        if (((const unsigned char*)header)[0x10] == 0x18) {
            return true;
        }
    }
    return false;
}
}

// From src/Rendering/0x0084C460_TexManager_TGA_Is32BitTrueColor.cpp
// FUNCTION: 0x0084C460
namespace TexManager {
bool __cdecl TGA::Is32BitTrueColor(const void* header)
{
    const unsigned char* p = (const unsigned char*)header;
    if (IsRLETrueColor(header) || p[2] == 2) {
        if (p[0x10] == 0x20) {
            return true;
        }
    }
    return false;
}
}

// From src/Rendering/0x0084C490_TexManager_TGA_GetFormatInfo.cpp
// FUNCTION: 0x0084C490
namespace TexManager {
const void* __cdecl TGA::GetFormatInfo(const void* header)
{
    static int s_formatInfo[5] = { 3, 4, 4, 0, 0 };
    if (Is24BitTrueColor(header)) {
        return s_formatInfo;
    }
    unsigned mask = Is32BitTrueColor(header) ? 0xffffffffu : 0u;
    return (const void*)(mask & (unsigned)&DAT_00b2b4c0);
}
}
