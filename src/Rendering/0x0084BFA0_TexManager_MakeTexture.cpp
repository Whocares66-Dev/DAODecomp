class TexManager
{
public:
	class DDS
	{
	public:
		static unsigned int* GetFormatInfo(const void* header);
		static bool IsCompressedFormatId(unsigned int formatId);
	};

	static void* CreateCompressedTextureFromDDS(int* header, int a2, int a3, void* formatInfo, int a4);
	static void* CreateUncompressedTextureFromDDS(int* header, int a2, int a3, void* formatInfo, int a4);
	static void* MakeTexture(int* header, int a2, int a3, int a4);
};

__declspec(noinline) bool TexManager::DDS::IsCompressedFormatId(unsigned int formatId)
{
	if (formatId == 0 || formatId == 1 || formatId == 2 || formatId == 9)
		return true;
	return false;
}

// FUNCTION: 0x0084BFA0
void* TexManager::MakeTexture(int* header, int a2, int a3, int a4)
{
	if (header[0] == 0x20534444 && header[1] == 0x7c && (header[2] & 0x1000) != 0 && (header[2] & 1) != 0) {
		unsigned int* formatInfo = DDS::GetFormatInfo(&header[0x13]);
		if (formatInfo != 0) {
			if (DDS::IsCompressedFormatId(*formatInfo) == true) {
				return CreateCompressedTextureFromDDS(header, a2, a3, formatInfo, a4);
			}
			return CreateUncompressedTextureFromDDS(header, a2, a3, formatInfo, a4);
		}
	}
	return 0;
}
