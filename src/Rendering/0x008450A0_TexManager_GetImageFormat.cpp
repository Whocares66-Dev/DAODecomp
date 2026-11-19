namespace std {
	struct wstring {
		wchar_t pad0[10];
		int length;
		int pad1;
		wstring substr(unsigned int off, unsigned int count) const;
		~wstring();
	};
}

namespace ECBase {
	class ECString {
	public:
		bool operator==(const void* other);
	};
}

extern std::wstring g_imageExtensionDds;
extern std::wstring g_imageExtensionTga;
extern std::wstring g_imageExtensionPng;
extern std::wstring g_imageExtensionJpg;

namespace TexManager {

class TextureManager {
public:
    int GetImageFileType(void* wpath);
};

}

// FUNCTION: 0x008450A0
int TexManager::TextureManager::GetImageFileType(void* wpath)
{
    std::wstring* s = (std::wstring*)wpath;
    int result = 4;
    if (s->length > 4) {
        std::wstring ext = s->substr(s->length - 4, 0xffffffff);
        if (((ECBase::ECString*)&ext)->operator==((const void*)&g_imageExtensionDds)) {
            result = 0;
        } else if (((ECBase::ECString*)&ext)->operator==((const void*)&g_imageExtensionTga)) {
            result = 1;
        } else if (((ECBase::ECString*)&ext)->operator==((const void*)&g_imageExtensionPng)) {
            result = 2;
        } else if (((ECBase::ECString*)&ext)->operator==((const void*)&g_imageExtensionJpg)) {
            result = 3;
        }
    }
    return result;
}
