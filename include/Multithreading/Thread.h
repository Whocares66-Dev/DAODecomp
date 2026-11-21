#pragma once

#include <windows.h>
#include <Multithreading/Mutex.h>

namespace std {
class string;
class wstring {
public:
    int pad[7];
    wstring(const wstring& o);
    ~wstring();
wstring(const wchar_t* s);
string FUN_004C3AE0();
};
}

namespace std {
class string {
public:
    int unk0;
    char* ptr;
    int pad[3];
    unsigned size;
    unsigned cap;
    const char* c_str() const { return cap >= 16 ? ptr : (const char*)&ptr; }
    ~string() { _Tidy(); }
    void _Tidy() {
        if (cap >= 16) operator delete(ptr);
        cap = 15;
        size = 0;
        *(char*)&ptr = 0;
    }
};
}

namespace Multithreading {
class Thread {
public:
    virtual ~Thread();  // slot 0, 0x004E6380
    virtual int Run();  // new slot 1, matched, 0x004E63A0
    static unsigned int __stdcall ThreadProc(void* thread);
    Thread(unsigned int mask, const std::wstring& n, bool a, bool b, bool suspended);
    bool Resume();
    bool Finish();
    bool WaitForExit();
    HANDLE unk4;  // +0x4 own, 2 files [width from tsv]; also: HANDLE threadHandle (own, 1 files), void* unk4 (own, 1 files), int unk4 (own, 1 files)
    DWORD unk8;  // +0x8 own, 1 files [width from tsv]; also: Task* unk8 (own, 1 files)
    std::wstring name;  // +0xC own, 3 files; overlapped by weaker: ? sem +0x20
    Mutex mutex;  // +0x28 own, 4 files [width from tsv]
    void* unk48;  // +0x48 own, 2 files
    unsigned int unk4C;  // +0x4C own, 2 files
    bool unk50;  // +0x50 own, 2 files
    bool unk51;  // +0x51 own, 2 files; also: unsigned char unk51 (own, 1 files)
    bool unk52;  // +0x52 own, 2 files
    bool unk53;  // +0x53 own, 2 files
    bool unk54;  // +0x54 own, 2 files
};
}

