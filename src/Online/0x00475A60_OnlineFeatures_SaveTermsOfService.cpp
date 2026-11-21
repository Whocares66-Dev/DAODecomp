namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    unsigned int size;
    int pad1;
    wstring(const wchar_t* s);
    wstring(const char* s);
    ~wstring();
    wstring operator+(const wchar_t* b) const;
};
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const std::wstring& Find(const std::wstring& name);
    std::wstring Path(const std::wstring& name);
};
class FileAccess {
public:
    FileAccess(const std::wstring& path, unsigned int access, unsigned int disposition, int accessHint);
    virtual ~FileAccess();
    unsigned int Write(void* buffer, unsigned int elementSize, unsigned int count);
    int handle;
    int pad[0x10];
};
}

extern int DAT_00AF0440;
extern int DAT_00AF0454;

class OnlineFeatures {
public:
    void SaveTermsOfService(void* text);
};

// FUNCTION: 0x00475A60
void OnlineFeatures::SaveTermsOfService(void* text)
{
    std::wstring full = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"TOS.txt";
    ECFileAccess::FileAccess* file = new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(full), DAT_00AF0440, DAT_00AF0454, 2);
    if (file != 0) {
        if (file->handle != -1) {
            std::wstring data((const char*)text);
            file->Write(text, data.size, 1);
        }
        delete file;
    }
}
