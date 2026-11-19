#include <windows.h>

extern "C" __declspec(dllimport) void* __stdcall BinkOpen(const char* name, unsigned flags);
void __cdecl operator_delete(void* p);

namespace std {
class wstring {
public:
    int pad0;
    wchar_t* ptr;
    int pad1[3];
    unsigned size;
    unsigned capacity;
    unsigned rfind(const wchar_t* s);
    ~wstring();
};
}

struct NarrowTmp {
    int pad0;
    char* ptr;
    int pad1[3];
    unsigned size;
    unsigned capacity;
};

namespace ECBase {
class ECString {
public:
    std::wstring Left(int n);
    std::wstring Right(int n);
    NarrowTmp* FUN_004C3AE0(NarrowTmp* out);
};
}

namespace Renderer {
class MoviePlayerInternal {
public:
    void* OpenBink(void* path, unsigned flags);
};
}

// FUNCTION: 0x00468A90
void* Renderer::MoviePlayerInternal::OpenBink(void* path, unsigned flags)
{
    std::wstring* p = (std::wstring*)path;
    ECBase::ECString* s = (ECBase::ECString*)path;
    int slash = (int)p->rfind(L"\\") + 1;
    std::wstring dirA = s->Left(slash);
    int cap = (int)p->size;
    int idx = (int)p->rfind(L"\\");
    std::wstring dirB = s->Right((cap - idx) - 1);
    wchar_t cwd[0x104];
    GetCurrentDirectoryW(0x104, cwd);
    SetCurrentDirectoryW(dirA.capacity >= 8 ? dirA.ptr : (wchar_t*)&dirA.ptr);

    NarrowTmp tmp;
    NarrowTmp* t = ((ECBase::ECString*)&dirB)->FUN_004C3AE0(&tmp);
    const char* name = t->capacity >= 0x10 ? t->ptr : (char*)&t->ptr;
    void* h = BinkOpen(name, flags);

    if (tmp.capacity >= 0x10) {
        operator_delete(tmp.ptr);
    }
    tmp.capacity = 0xf;
    tmp.size = 0;
    *(char*)&tmp.ptr = 0;
    SetCurrentDirectoryW(cwd);
    return h;
}
