// TexManager::TextureManager::MakeTextureHandle 0x008456D0: a thiscall member (the callers load ecx from
// TextureManager::Get 0x008472C0; the body never reads it), the result slot and four arguments on the stack, ret 0x14.

#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
#include "TexManager/DDSResourceHelper.h"
#include "Stub.h"

namespace D3DDriver {
	class D3DGraphicsDriverManager {
	public:
		static D3DGraphicsDriverManager* Get();
		virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
		virtual void unk10(); virtual void unk14(); virtual void unk18();
		virtual void* unk1C();
	};
}

namespace TexManager {
	void* MakeTexture(int* header, int a2, int a3, int a4);  // 0x0084BFA0
}

typedef Multithreading::SynchSafePointer<Graphics::Texture> SSP;

// FUNCTION: 0x008456D0
void* TexManager::TextureManager::MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag)
{
	volatile int tmp = 0;
	void* device = D3DDriver::D3DGraphicsDriverManager::Get()->unk1C();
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
