// Candidate for 0x0084BF60 TexManager::CreateCompressedTextureFromDDS.

namespace TexManager {
struct DDS {
    static bool IsVolume(const unsigned char* ddsHeader);
    static bool IsCubeMap(const unsigned int* caps);
};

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

