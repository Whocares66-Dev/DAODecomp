#include <windows.h>
#include <xstring>
#include "ECBase/ECString.h"
#include "MD5.h"

extern "C" __declspec(dllimport) void* __stdcall BinkOpen(const char* name, unsigned flags);

struct NarrowLayout { int allocator; char* ptr; int bufferTail[3]; unsigned size; unsigned capacity; };

namespace Renderer {
class MoviePlayerInternal {
public:
    void* OpenBink(void* path, unsigned flags);
};
}

#pragma inline_depth(255)
// FUNCTION: 0x00468A90
void* Renderer::MoviePlayerInternal::OpenBink(void* path, unsigned flags)
{
    ECBase::ECString* p = (ECBase::ECString*)path;
    ECBase::ECString* s = (ECBase::ECString*)path;
    int slash = (int)p->rfind(L"\\") + 1;
    ECBase::ECString dirA = s->Left(slash);
    int cap = (int)p->size();
    int idx = (int)p->rfind(L"\\");
    ECBase::ECString dirB = s->Right((cap - idx) - 1);
    wchar_t cwd[0x104];
    GetCurrentDirectoryW(0x104, cwd);
    SetCurrentDirectoryW(dirA.c_str());

    NarrowLayout tmp;
    // Reuse the existing declaration of the unnamed thiscall conversion.
    typedef std::string* (ECBase::ECString::*Narrow)(std::string*);
    std::string* t = (dirB.*reinterpret_cast<Narrow>(&WString::FUN_004C3AE0))((std::string*)&tmp);
    NarrowLayout* view = (NarrowLayout*)t;
    const char* name = view->capacity >= 0x10 ? view->ptr : (char*)&view->ptr;
    void* h = BinkOpen(name, flags);
    if (tmp.capacity >= 0x10) ::operator delete(tmp.ptr);
    tmp.capacity = 0xf;
    tmp.size = 0;
    *(char*)&tmp.ptr = 0;
    SetCurrentDirectoryW(cwd);
    return h;
}





