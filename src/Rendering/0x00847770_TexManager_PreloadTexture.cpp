#include "TexManager/DDSResourceHelper.h"

namespace TexManager {
	void PreloadTexture(void* resource, void* data, int size);
}

// the result slot MakeTextureHandle constructs in place; released by hand
struct MadeHandle {
	int pad[2];
};

// FUNCTION: 0x00847770
void TexManager::PreloadTexture(void* resource, void* data, int size)
{
	if (resource != 0 && data != 0 && *(int*)resource != 0) {
		MadeHandle local;
		TexManager::TextureManager::Get()->MakeTextureHandle(&local, data, size, resource, false);
		((Multithreading::SynchSafePointer<int>*)&local)->Release();
	}
}
