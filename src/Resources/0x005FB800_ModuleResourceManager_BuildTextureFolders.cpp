namespace std {
class wstring {
public:
    void* allocator;
    union { wchar_t buf[8]; wchar_t* ptr; } storage;
    unsigned size, capacity;
    wstring();
    wstring(const wchar_t* value);
    wstring(const char* value);
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring operator+(const wstring& rhs) const;
    wstring operator+(const wchar_t* rhs) const;
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString* Assign(const wchar_t* value);
};
}
class ModuleResourceManager {
public:
    static void __stdcall BuildTextureFolders(int quality, std::wstring& texturesFolder, std::wstring& patchTexturesFolder);
};

// FUNCTION: 0x005FB800
void __stdcall ModuleResourceManager::BuildTextureFolders(int quality, std::wstring& texturesFolder, std::wstring& patchTexturesFolder)
{
    ECBase::ECString qualityName;
    switch (quality) {
    case 2:
        qualityName.Assign(L"high");
        break;
    default:
        qualityName.Assign(L"medium");
        break;
    }
    {
        texturesFolder = std::wstring(L"textures") + "\\" + qualityName + L"\\";
    }
    {
        patchTexturesFolder = std::wstring(L"textures") + "\\" + L"patch_" + qualityName + L"\\";
    }
}
