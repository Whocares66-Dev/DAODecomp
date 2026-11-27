#include "TexManager/TextureManager.h"
#include "Graphics/IMemoryFootprint.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/Texture.h"
#include "Multithreading/SynchSafePointer.h"
#include "TexManager/DDSResourceHelper.h"
#include "Stub.h"
#include "ECFileAccess/FileAccess.h"

extern unsigned char g_textureManagerCreated;

namespace TexManager {
void* MakeTexture(int* header, int a2, int a3, int a4);
}


typedef Multithreading::SynchSafePointer<Graphics::Texture> SSP;

extern ECBase::ECString g_defaultMissingTextureName;

extern unsigned int DAT_00AF0444;

extern unsigned int DAT_00AF0458;

// From src/Rendering/0x00844F10_TexManager_TextureManager_DestroyInstance.cpp
// FUNCTION: 0x00844F10
void TexManager::TextureManager::DestroyInstance()
{
    if (s_instance != 0) {
        delete s_instance;
        s_instance = 0;
    }
}

// From src/Rendering/0x008456D0_TexManager_MakeTextureHandle.cpp
// FUNCTION: 0x008456D0
void* TexManager::TextureManager::MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag)
{
	volatile int tmp = 0;
	void* device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
	if (existingHandle == 0) {
		SSP local(existingHandle);
		void* r = MakeTexture((int*)ddsData, size, (int)device, flag);
		if (r != 0) {
			void* target = new Graphics::Texture();
			local = (Graphics::Texture*)target;
			((Stub*)local.Get())->SetDword_0xC((int)r);
		}
		((SSP*)outHandle)->SSP::SynchSafePointer(local);
		return outHandle;
	} else {
		((SSP*)existingHandle)->Get()->ReleaseNative();
		void* r = MakeTexture((int*)ddsData, size, (int)device, flag);
		((Stub*)((SSP*)existingHandle)->Get())->SetDword_0xC((int)r);
		if (r == 0) {
			*(SSP*)existingHandle = (Graphics::Texture*)0;
		}
		((SSP*)outHandle)->SSP::SynchSafePointer(*(SSP*)existingHandle);
		return outHandle;
	}
}

// FUNCTION: 0x00846990
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::LoadTextureFile(ECBase::ECString* path, int flags)
{
    Multithreading::SynchSafePointer<Graphics::Texture> result(0);
    ECFileAccess::FileAccess file(*path, DAT_00AF0444, DAT_00AF0458, 2);
    if (file.handle != (void*)-1) {
        unsigned int size = file.Size();
        unsigned int size2 = file.Size();
        char* buf = new char[size2];
        if (buf != 0 && file.Read(buf, size, 1) == size) {
            switch (GetImageFormat(path)) {
            case 0:
            case 4:
                result = MakeTextureHandle(buf, size, 0, flags);
                break;
            case 1:
                result = LoadTGA(buf, 0, flags);
                break;
            case 2:
            case 3:
                result = LoadWithD3DX(buf, size, 0, flags);
                break;
            default:
                break;
            }
        }
        delete[] buf;
    }
    if (result.target == 0) {
        result = Load(g_defaultMissingTextureName, flags, 0);
    }
    return result;
}

// From src/Rendering/0x008472C0_TexManager_TextureManager_Get.cpp
// FUNCTION: 0x008472C0
TexManager::TextureManager* TexManager::TextureManager::Get()
{
    TextureManager* result = s_instance;
    if (s_instance == 0) {
        result = new TextureManager();
        s_instance = result;
    }
    g_textureManagerCreated = 1;
    return result;
}
