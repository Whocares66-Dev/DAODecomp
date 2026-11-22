
// best attempt, score 68 (0 = match), Claude Haiku (subscription): score 68: 68 bytes differ, all in the two inlined String destructors (the if (cap>0xf) operator delete; cap=0xf; size=0; buf[0]=0 blocks at +0x256 and +0x310). Original: cmp [esp+0x34],0x10 / jb, then mov [esp+0x34],0xf as an immediate. Ours: VC8 keeps 0xf in esi (mov esi,0xf; cmp; jbe; mov [esp+0x34],esi). Writing capacity >= 0x10 gives the original compare, but then the 0 that the original keeps in ebp (xor ebp,ebp at +0x5a) is pushed as immediate 0 instead and the score goes to 778. Everything else matches: prologue, frame 0x154 (needs SoundEventInstance 0xc8 bytes, content at +0x70), LoadEvent/GetProperty/Find/Left/substr/operator= order, the string temporaries at 0x1c/0x38/0x54/0x70, the g_voiceCategoryNames loop, the byte loop with strcmp. What helped: the Left result passed through a __forceinline AsString(const wstring&) cast so the temporaries get the original slots (805 to 412); the string data pointer hoisted before the byte loop (412 to 100). Tried without gain: unsigned capacity, swapped ternaries in c_str/data, pointer-then-override data(), a zero local, uninitialised pb, pb declared before cur (that one helped: 401 to 372). Untested idea: a source shape that makes VC8 hold 0 in ebp without also CSE-ing 0xf into esi.
#include <windows.h>
#include <string.h>
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class String;

namespace std {
class wstring {
public:
    int pad0;
    union { wchar_t* ptr; wchar_t buf[8]; } storage;
    int size;
    unsigned int capacity;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
    wstring substr(unsigned pos, unsigned count) const;
    String FUN_004C3AE0() const;
    const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : storage.buf; }
};
}

class String {
public:
    int pad0;
    union { char* ptr; char buf[16]; } storage;
    int size;
    unsigned int capacity;
    std::wstring ToLowerAscii() const;
    const char* data() const { return capacity >= 0x10 ? storage.ptr : storage.buf; }
    ~String() {
        if (capacity >= 16) ::operator delete(storage.ptr);
        capacity = 0xf;
        size = 0;
        storage.buf[0] = 0;
    }
};

__forceinline String* AsString(const std::wstring& s) { return (String*)&s; }

extern std::wstring g_allLinesListName;
extern const wchar_t* g_voiceCategoryNames[4];

namespace ECBase {
class ECString {
public:
    int FUN_004C10F0(const wchar_t* s, unsigned n);
    std::wstring Left(unsigned n) const;
    int Find(const wchar_t* s, unsigned pos) const;
    static void Format(void* dest, unsigned short* format, ...);
};
}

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
    std::wstring folder;
    std::wstring sub;
    int slash = ((ECBase::ECString*)name)->FUN_004C10F0(L"/", 0xffffffff);
    if (slash >= zero) {
        int next = slash + 1;
        folder = AsString(((ECBase::ECString*)name)->Left(next))->ToLowerAscii();
        sub = ((std::wstring*)name)->substr(next, 0xffffffff);
    }
    if (((ECBase::ECString*)&folder)->Find(L"/vo/", 0) > 0) {
        std::wstring cat;
        unsigned char* pb;
        const wchar_t* const* cur = g_voiceCategoryNames;
        do {
            ECBase::ECString::Format(&cat, (unsigned short*)L"%s%s", folder.c_str(), *cur);
            if (inst.content->LoadEvent(&cat, 0, true)) {
                if (inst.GetProperty((int)&g_allLinesListName, &pb)) {
                    String d = sub.FUN_004C3AE0();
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

