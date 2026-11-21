#include <intrin.h>
#include "MD5.h"
namespace std {
class wstring {
public:
    int unk0;
    wchar_t* bufPtr;   // +4 (inline buffer when capacity < 8)
    int unk8;
    int unkC;
    int unk10;
    unsigned size;          // +0x14
    unsigned capacity;      // +0x18
    wstring(const wchar_t* text);
    ~wstring();
    wstring substr(unsigned pos, unsigned count);
    void resize(unsigned n);
    wchar_t* At(unsigned i) { if(i<=size) { wchar_t* p=capacity>=8 ? bufPtr : (wchar_t*)&bufPtr; return p+i; } _ReadWriteBarrier(); unsigned n=size; wchar_t* p=capacity>=8 ? bufPtr : (wchar_t*)&bufPtr; return p+n; }
};
wstring operator+(const wchar_t* a, const wstring& b);
}

class String {
public:
    int WideToLong();
};

class OfferManager {
public:
    static void __stdcall DecodeObfuscatedString(std::wstring* key, std::wstring* s);
};

// FUNCTION: 0x004988B0
void __stdcall OfferManager::DecodeObfuscatedString(std::wstring* key, std::wstring* s)
{
    if (s->size != 0) {
        if (key->size != 0) {
            unsigned char digest[16]; memset(digest, 0, sizeof(digest));
            MD5 md5;
            md5.HashString((WString*)key, digest);
            int k = 0;
            for (unsigned i = 0; i < (unsigned)s->size; i += 2) {
                if (k == 0x10) {
                    k = 0;
                }
                unsigned char b = (unsigned char)((String*)&(L"0x" + s->substr(i, 2)))->WideToLong();
                b ^= digest[k];
                wchar_t* p = s->At(i >> 1);
                *p = (wchar_t)(b + 0x30);
                k++;
            }
            s->resize((unsigned)s->size >> 1);
        }
    }
}

