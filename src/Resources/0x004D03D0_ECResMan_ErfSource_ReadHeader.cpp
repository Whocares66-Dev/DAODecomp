#include <windows.h>
#include <wchar.h>
#include <string.h>
#define wstring BaseWString
#include "ECBase/ECString.h"
#include <hash_map>
#undef wstring
#include "CBWCXor.h"

#include "ECFileAccess/FileAccess.h"

#include <hash_map>
#include "Multithreading/Mutex.h"
namespace std {
    template<class C, class T, class A> class ResourceBasicString;
    typedef ResourceBasicString<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > ResourceWString;
}
#define basic_string ResourceBasicString
#define wstring ResourceWString
#define ECString ResourceECString
#include "ECResMan/ResourceSource.h"
#undef ECString
#undef wstring
#undef basic_string

// ToLowerAscii constructs the result in its caller's return slot.
typedef std::ResourceWString (String::*LowerByValue)();
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class CBWCBlowFish {
public:
    CBWCBlowFish();
    char pad[0x105c];
};

namespace ECResMan {

class ErfSource : public ResourceSource {
public:
    int unk8C;
    int unk90;
    int unk94;
    unsigned char keyCheck[16];            // +0x98
    void* cipher;               // +0xA8
    int unkAC;
    int key[2];                 // +0xB0
    ECFileAccess::FileAccess* file;   // +0xB8
    bool ReadHeader(unsigned int* outCount, unsigned int* outUnused, unsigned short* outFlags);
};

}

// FUNCTION: 0x004D03D0
bool ECResMan::ErfSource::ReadHeader(unsigned int* outCount, unsigned int* outUnused, unsigned short* outFlags)
{
    wchar_t magic[8];
    struct Header20 { wchar_t magic[8]; unsigned int data[4]; } h20;
    struct Header22 { wchar_t magic[8]; unsigned int data[10]; } h22;
    bool result = false;
    *outCount = 0;
    *outUnused = 0;
    CBWCXor* ec = (CBWCXor*)outFlags;
    *(unsigned short*)ec = 0;
    if (Lock(false)) {
        if (file != 0) {
            if (file->Read(magic, 0x10, 1) == 0x10) {
                if (wcsncmp(magic, L"ERF V2.0", 8) == 0) {
                    if (file->Read(h20.data, 0x10, 1) == 0x10) {
                        *outCount = h20.data[0];
                        int dot = name.FUN_004C10F0(L".", 0xffffffff);
                        if (dot > 0) {
                            int prev = name.FUN_004C10F0(L".", dot - 1);
                            if (prev > 0) {
                                LowerByValue lower = reinterpret_cast<LowerByValue>(&String::ToLowerAscii);
                                if (((ECBase::ECString&)(((String&)reinterpret_cast<const ECBase::ECString&>(name).CheckedSubstring(prev, dot - prev)).*lower)()).operator==(L".gpu"))
                                    *(unsigned short*)ec |= 0x10;
                            }
                        }
                        result = true;
                    }
                } else if (wcsncmp(magic, L"ERF V2.2", 8) == 0) {
                    if (file->Read(h22.data, 0x28, 1) == 0x28) {
                        *outCount = h22.data[0];
                        int dot = name.FUN_004C10F0(L".", 0xffffffff);
                        if (dot > 0) {
                            int prev = name.FUN_004C10F0(L".", dot - 1);
                            if (prev > 0) {
                                LowerByValue lower = reinterpret_cast<LowerByValue>(&String::ToLowerAscii);
                                if (((ECBase::ECString&)(((String&)reinterpret_cast<const ECBase::ECString&>(name).CheckedSubstring(prev, dot - prev)).*lower)()).operator==(L".gpu"))
                                    *(unsigned short*)ec |= 0x10;
                            }
                        }
                        *(volatile int*)&unk90 = h22.data[4];
                        *(volatile int*)&unk94 = h22.data[5];
                        *(volatile int*)&unk8C = 1;
                        ((volatile unsigned*)keyCheck)[0] = h22.data[6];
                        ((volatile unsigned*)keyCheck)[1] = h22.data[7];
                        ((volatile unsigned*)keyCheck)[2] = h22.data[8];
                        ((volatile unsigned*)keyCheck)[3] = h22.data[9];
                        _ReadWriteBarrier();
                        if (cipher != 0) {
                            ::operator delete(cipher);
                            cipher = 0;
                        }
                        unsigned int kind = unk90 & 0xf0;
                        switch (kind) {
                        case 0: result = true; break;
                        case 0x10: cipher = new CBWCXor(); result = true; break;
                        case 0x20: cipher = new CBWCBlowFish(); result = true; break;
                        }
                    }
                }
            }
        }
        Unlock();
    }
    return result;
}


