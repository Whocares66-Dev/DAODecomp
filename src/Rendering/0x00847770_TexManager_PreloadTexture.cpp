namespace Multithreading {
	struct SynchSafePointer {
		int pad[2];
		void Release();
	};
}

class TexManager
{
public:
	class TextureManager
	{
	public:
		static TextureManager* Get();
	};

	void MakeTextureHandle(Multithreading::SynchSafePointer* outHandle, void* data, int size, void* resource, bool flag);

	static void PreloadTexture(void* resource, void* data, int size);
};

// FUNCTION: 0x00847770
void TexManager::PreloadTexture(void* resource, void* data, int size)
{
	if (resource != 0 && data != 0 && *(int*)resource != 0) {
		Multithreading::SynchSafePointer local;
		((TexManager*)TexManager::TextureManager::Get())->MakeTextureHandle(&local, data, size, resource, false);
		local.Release();
	}
}
