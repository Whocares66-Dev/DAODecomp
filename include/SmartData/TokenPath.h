#pragma once
#ifdef DAO_TOKEN_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#else
namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    unsigned find(unsigned short c, unsigned off);
    __forceinline const wchar_t* c_str() const {
        return (unsigned)pad[6] >= 8 ? (const wchar_t*)pad[1] : (const wchar_t*)&pad[1];
    }
};
}
#endif
namespace SmartData {
class TokenPath {
public:
    std::wstring text;
    union {
        int unk1C[28];
        int segs[14][2];
        struct { int padding[27]; unsigned count; };
    };
    void* operator=(const TokenPath& other);
    void* GetSegment(void* out, unsigned index);
    static void __stdcall SplitText(void* text, unsigned short sep, void* pairs, void* count);
    void SplitText(TokenPath* text, unsigned short sep, int* pairs, unsigned* count);
    TokenPath(const std::wstring& path, int separatorMode);
};
}

