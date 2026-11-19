#include <windows.h>

#ifdef CreateDirectory
#undef CreateDirectory
#endif

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int rfind(const wchar_t* s) const;
    wstring substr(unsigned int off, unsigned int count) const;
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned int size;
    unsigned int capacity;
};
}

namespace ECFileAccess {
bool CreateDirectory(const std::wstring& path, bool recursive);

class FileAccess {
public:
    FileAccess(std::wstring& path, unsigned int access, unsigned int disposition, int accessHint);
    virtual ~FileAccess();
    void* handle;
    int pad8[4];
    unsigned int unk18;
    int pad1C[4];
    void* unk2C;
    void* unk30;
    void* unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
};
}

// FUNCTION: 0x004C9170
ECFileAccess::FileAccess::FileAccess(std::wstring& path, unsigned int access, unsigned int disposition, int accessHint)
{
    unsigned int flags;
    switch (accessHint) {
    case 0:
        flags = 0x8000000;
        break;
    case 1:
        flags = 0x10000000;
        break;
    default:
        flags = 0;
        break;
    }
    unk40 = 0;
    unk44 = 0;
    unk38 = 0;
    unk3C = 0;
    if (path.size <= 0) {
        unk30 = (void*)-1;
        unk34 = (void*)-1;
        handle = (void*)-1;
        return;
    }
    unk30 = (void*)-1;
    unk34 = (void*)-1;
    if (access == 1) {
        const wchar_t* name = path.capacity >= 8 ? path.ptr : path.buf;
        handle = CreateFileW(name, 1, 7, 0, 3, 0x42000000, 0);
        unk30 = CreateEventW(0, 1, 0, 0);
        unk34 = CreateEventW(0, 1, 0, 0);
        if (unk30 != (void*)-1 && unk34 != (void*)-1) {
            unk18 = (unsigned int)unk30;
            unk2C = unk34;
            return;
        }
        handle = (void*)-1;
        return;
    }
    if (access == 0x80000000) {
        const wchar_t* name = path.capacity >= 8 ? path.ptr : path.buf;
        handle = CreateFileW(name, 0x80000000, 1, 0, disposition, flags | 0x80, 0);
        return;
    }
    int pos = path.rfind(L"\\");
    if (pos != -1) {
        ECFileAccess::CreateDirectory(path.substr(0, pos + 1), true);
    }
    const wchar_t* name = path.capacity >= 8 ? path.ptr : path.buf;
    handle = CreateFileW(name, access, 3, 0, disposition, 0x80, 0);
}
