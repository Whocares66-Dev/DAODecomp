// Wide values use the engine allocator, including the checked substring result.
#include <windows.h>
#include <string.h>
#include <new>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class String;

class String {
public:
    int pad0;
    union { char* ptr; char buf[16]; } storage;
    int size;
    unsigned int capacity;
    String FUN_004C3AE0() const;
    ECBase::ECString ToLowerAscii() const;
    const char* data() const { return capacity >= 0x10 ? storage.ptr : storage.buf; }
    ~String() {
        if (capacity >= 16) ::operator delete(storage.ptr);
        capacity = 0xf;
        size = 0;
        storage.buf[0] = 0;
    }
};

__forceinline String* AsString(const ECBase::ECString& s) { return (String*)&s; }

extern ECBase::ECString g_allLinesListName;
extern const wchar_t* g_voiceCategoryNames[4];

class SoundContent {
public:
    virtual void vf0();
    virtual bool LoadEvent(void* name, int zero, bool precache);
};

class SoundEventInstance {
public:
    SoundEventInstance();
    ~SoundEventInstance();
    char pad0[0x70];
    SoundContent* content;
    char pad1[0xc8 - 0x74];
    bool GetProperty(int a, void* out);
};

class SoundManager {
public:
    bool EventExists(void* name);
};

// FUNCTION: 0x005BBBD0
bool SoundManager::EventExists(void* name)
{
    SoundEventInstance inst;
    int zero = 0;
    if (inst.content->LoadEvent(name, zero, zero != 0)) {
        return true;
    }
    ECBase::ECString folder;
    ECBase::ECString sub;
    int slash = ((ECBase::ECString*)name)->FUN_004C10F0(L"/", 0xffffffff);
    if (slash >= zero) {
        int next = slash + 1;
        folder = AsString(((ECBase::ECString*)name)->Left(next))->ToLowerAscii();
        sub = ((const ECBase::ECString*)name)->CheckedSubstring((unsigned)next, 0xffffffff);
    }
    if (((ECBase::ECString*)&folder)->Find(L"/vo/", 0) > 0) {
        ECBase::ECString cat;
        unsigned char* pb;
        const wchar_t* const* cur = g_voiceCategoryNames;
        do {
            ECBase::ECString::Format(&cat, (unsigned short*)L"%s%s", folder.c_str(), *cur);
            if (inst.content->LoadEvent(&cat, 0, true)) {
                if (inst.GetProperty((int)&g_allLinesListName, &pb)) {
                    String d = AsString(sub)->FUN_004C3AE0();
                    const char* dp = d.storage.ptr;
                    if (d.capacity < 0x10) dp = d.storage.buf;
                    unsigned char buf[16];
                    int n = 0;
                    unsigned char c;
                    const unsigned char* p = pb;
                    do {
                        c = *p;
                        if (c == 0 || c == 0x3b) {
                            buf[n] = 0;
                            if (strcmp((const char*)buf, dp) == 0) {
                                _ReadWriteBarrier();
                                return true;
                            }
                            n = 0;
                        } else {
                            buf[n] = c;
                            n++;
                            if (n > 0xf) n = 0xf;
                        }
                        p++;
                    } while (c != 0);
                    _ReadWriteBarrier();
                }
            }
            cur++;
        } while ((int)cur < (int)g_voiceCategoryNames + 0x10);
    }
    return false;
}

