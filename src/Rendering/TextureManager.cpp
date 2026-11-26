#include "TexManager/TextureManager.h"
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
#include "TexManager/DDSResourceHelper.h"
#include "Stub.h"

extern unsigned char g_textureManagerCreated;

// TexManager::TextureManager::MakeTextureHandle 0x008456D0: a thiscall member (the callers load ecx from
// TextureManager::Get 0x008472C0; the body never reads it), the result slot and four arguments on the stack, ret 0x14.




namespace TexManager {
	void* MakeTexture(int* header, int a2, int a3, int a4);  // 0x0084BFA0
}

typedef Multithreading::SynchSafePointer<Graphics::Texture> SSP;

// From src/Rendering/0x00844F10_TexManager_TextureManager_DestroyInstance.cpp
// FUNCTION: 0x00844F10
void TexManager::TextureManager::DestroyInstance()
{
    if (s_instance != 0) {
        delete s_instance;
        s_instance = 0;
    }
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
