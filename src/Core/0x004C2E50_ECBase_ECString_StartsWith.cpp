#include <wchar.h>
namespace ECMemory {
void __cdecl operator_delete(void* p) throw();
}

namespace std {
struct wstring {
    int pad[7];
    __forceinline wstring(const wchar_t* s) {
        pad[6] = 7;
        pad[5] = 0;
        ((wchar_t*)&pad[1])[0] = 0;
        assign(s, (unsigned)wcslen(s));
    }
    ~wstring() {
        if ((unsigned)pad[6] >= 8)
            ECMemory::operator_delete((void*)pad[1]);
    }
    void* assign(const wchar_t* ptr, unsigned int count);
    int compare(unsigned int pos, unsigned int n, const wchar_t* s, unsigned int count) const;
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    static wchar_t s_emptyChars[];
    bool StartsWith(wchar_t* s, unsigned n);
};
}

// FUNCTION: 0x004C2E50
bool ECBase::ECString::StartsWith(wchar_t* s, unsigned n)
{
    if (!s) s = s_emptyChars;
    wchar_t* str = s;
    unsigned slen;
    unsigned uVar6 = unk14;
    if (uVar6 < n) {
        if (uVar6 == wcslen(str)) n = uVar6;
        else return false;
    } else {
        if (wcslen(str) < n) return false;
    }
    uVar6 = n;
    std::wstring tmp(str);
    ECString* t = (ECString*)&tmp;
    unsigned k = uVar6;
    if ((unsigned)t->unk14 < uVar6)
        k = (unsigned)t->unk14;
    void* tp = t->data4;
    if (t->capacity18 < 8)
        tp = (void*)&t->data4;
    return ((std::wstring*)this)->compare(0, uVar6, (const wchar_t*)tp, k) == 0;
}

