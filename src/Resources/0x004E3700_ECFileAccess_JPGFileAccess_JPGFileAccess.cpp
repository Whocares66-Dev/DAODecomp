#include <windows.h>

namespace std {
template<class K, class V>
struct map {
    void _Erase(void* node);
    int unk0;
    void* head;
    unsigned int size;
};
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(void* path, unsigned int access, unsigned int disposition, int accessHint);
    virtual ~FileAccess();
    HANDLE handle;
};

class ImageTextInfo : public std::map<std::wstring, std::wstring> {
public:
    ImageTextInfo(std::wstring value);
    ~ImageTextInfo();
};

class JPGFileAccess : public FileAccess {
public:
    JPGFileAccess(void* path, void* b, void* c, void* d);
    virtual ~JPGFileAccess();
    void ReadExif();
    char pad0[0x48 - 0x08];
    unsigned char isDragonAgeImage;
    char pad1[0x4C - 0x49];
    ImageTextInfo imageText;
    char pad2[0x90 - 0x58];
    std::wstring name;
};
}

// FUNCTION: 0x004E3700
ECFileAccess::JPGFileAccess::JPGFileAccess(void* path, void* b, void* c, void* d)
    : FileAccess(path, (unsigned int)b, (unsigned int)c, (int)d), isDragonAgeImage(0), imageText(std::wstring())
{
    name = *(std::wstring*)path;
    ReadExif();
}
