// Candidate for 0x008456D0 TexManager::MakeTextureHandle.

namespace General {
	class SafePointer {
	public:
		void* Assign(void* target);
	};
}

namespace Multithreading {
	template<class T>
	class SynchSafePointer : public General::SafePointer {
	public:
		void* ptr;
		int unk4;
		SynchSafePointer(void* object);
		SynchSafePointer(const SynchSafePointer& other);
		~SynchSafePointer();
	};
}

namespace Graphics {
	class Texture {
	public:
		int pad[27];
		Texture(int a);
		void ReleaseNative();
	};
}

class Stub {
public:
	void* GetDword_0x0();
	void SetDword_0xC(int v);
};

namespace D3DDriver {
	class D3DGraphicsDriverManager {
	public:
		static D3DGraphicsDriverManager* Get();
		virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
		virtual void unk10(); virtual void unk14(); virtual void unk18();
		virtual void* unk1C();
	};
}

class TexManager {
public:
	static void* MakeTexture(int* header, int a2, int a3, int a4);
	static void* __stdcall MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag);
};

struct Zero {
	void* p;
	Zero() : p(0) {}
};

typedef Multithreading::SynchSafePointer<int> SSP;

// FUNCTION: 0x008456D0
void* __stdcall TexManager::MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag)
{
	volatile int tmp = 0;
	void* device = D3DDriver::D3DGraphicsDriverManager::Get()->unk1C();
	if (existingHandle == 0) {
		SSP local(existingHandle);
		void* r = MakeTexture((int*)ddsData, size, (int)device, flag);
		if (r != 0) {
			void* target = new Graphics::Texture(1);
			local.Assign(target);
			((Stub*)((Stub*)&local)->GetDword_0x0())->SetDword_0xC((int)r);
		}
		((SSP*)outHandle)->SSP::SynchSafePointer(local);
		return outHandle;
	} else {
		((Graphics::Texture*)((Stub*)existingHandle)->GetDword_0x0())->ReleaseNative();
		void* r = MakeTexture((int*)ddsData, size, (int)device, flag);
		((Stub*)((Stub*)existingHandle)->GetDword_0x0())->SetDword_0xC((int)r);
		if (r == 0) {
			((SSP*)existingHandle)->Assign(0);
		}
		((SSP*)outHandle)->SSP::SynchSafePointer(*(SSP*)existingHandle);
		return outHandle;
	}
}
