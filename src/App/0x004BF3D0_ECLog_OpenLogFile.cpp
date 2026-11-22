
// best attempt, score 20 (0 = match), Claude Haiku (subscription): Score 20 (best.cpp = candidate.cpp), 8 bytes differ in two places, everything else (prologue, the three operator+ chains, the new/FileAccess ctor, Seek, the wcsncpy clamp, the time string, the WriteWString path, the Mutex/unlock and the epilogue) lines up. (1) The wide-length loop in the narrow path: the original is `mov cx,[eax]; add eax,2; cmp cx,di` (16-bit load, compared with a zero held in edi); with a wchar_t/unsigned short local this comes out `movzx ecx,word ptr [eax]`, and the direct `while (*e++ != 0)` form gives `mov dx` + test (and moves the q pointer to ecx). (2) After wcstombs_s the original does `mov eax,edi` BEFORE `add esp,0x14` and then `lea edx,[eax+1]` from eax; ours does add esp first and computes lea from edi. Start/f declaration order does not change this. Tried and rejected: c_str as p=ptr; if(cap<8) p=buf (registers ebx/ebp swap across the whole function, score 508); a hoisted count local for the wcsncpy clamp (508); the VC8 ternary `capacity >= 8 ? storage.ptr : storage.buf` (kept, best). Found: the file=0 store must sit inside the delete branch of `if (file && file->handle != -1) {...} else { if (file) { delete file; file = 0; } }`, which is the shape that removes the 3-4 byte shift. Suspect: the source has a 16-bit typed loop variable or a different loop form for the wide length; not found in 15 checks.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    unsigned int length;
    unsigned int capacity;
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring operator+(const wstring& r) const;
    wstring operator+(wchar_t c) const;
    wstring operator+(unsigned int v) const;
    wstring operator+(const wchar_t* s) const;
    void append(const wchar_t* s);
    wstring substr(unsigned int pos, unsigned int count) const;
    const wchar_t* c_str() const {
        return capacity >= 8 ? storage.ptr : storage.buf;
    }
};
}

extern std::wstring g_emptyString;
extern unsigned int DAT_00AF0440;
extern unsigned int DAT_00AF045C;
extern unsigned char DAT_00AF0462;

namespace Multithreading {

}

namespace ECBase {
class ECString {
public:
    std::wstring unk0;
    void Assign(const wchar_t* s);
};
}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    void* handle;
    char pad8[0x40];
    FileAccess(std::wstring& path, unsigned int access, unsigned int disposition, int accessHint);
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
    unsigned int Write(void* buffer, unsigned int elementSize, unsigned int count);
    bool WriteUtf16Bom();
    unsigned int WriteWString(const std::wstring& s, unsigned int count);
};
}

class ECLog {
public:
    void OpenLogFile();
    std::wstring logName;
    std::wstring logFolder;
    ECFileAccess::FileAccess* file;
    unsigned int entryCount;
    unsigned int entryLimit;
    unsigned char unk44;
    unsigned char mode;
    char pad46[0x878 - 0x46];
    bool enabled;
    char pad879[3];
    bool writeWide;
    char pad87D[3];
    Multithreading::Mutex* lock;
    static wchar_t s_logFilePath[260];
};

extern "C" __int64 __cdecl _time64(__int64* timer);
extern "C" wchar_t* __cdecl _wctime64(const __int64* timer);

// FUNCTION: 0x004BF3D0
void ECLog::OpenLogFile()
{
    if (!enabled) {
        return;
    }
    lock->Lock(-1);
    if (file != 0) {
        delete file;
        file = 0;
    }
    unk44 = 1;
    std::wstring name = logFolder + logName + L'_' + (unsigned int)unk44 + L".log";
    file = new ECFileAccess::FileAccess(name, DAT_00AF0440, DAT_00AF045C, 2);
    if (file != 0 && file->handle != (void*)-1) {
        file->Seek(DAT_00AF0462, 0, 0);
    }
    wcsncpy(s_logFilePath, name.c_str(), name.length > 0x104 ? 0x104 : name.length);
    if (file != 0 && file->handle != (void*)-1) {
        {
            std::wstring ts = g_emptyString;
            if (!writeWide) {
                file->WriteUtf16Bom();
            }
            __int64 t;
            _time64(&t);
            wchar_t* ct = _wctime64(&t);
            ((ECBase::ECString*)&ts)->Assign(ct);
            ts = ts.substr(0, ts.length - 1);
            ts.append(L"\r\n================================================================================");
            ts.append(L"\r\nLEVEL\tMESSAGE");
            ts.append(L"\r\n");
            if (!writeWide) {
                file->WriteWString(ts, ts.length);
            } else {
                size_t converted = 0;
                const wchar_t* p = ts.c_str();
                size_t size = (wcslen(p) + 1) * 2;
                char* dst = (char*)malloc(size);
                wcstombs_s(&converted, dst, size, ts.c_str(), size);
                file->Write(dst, 1, strlen(dst));
                free(dst);
            }
        }
    } else {
        if (file != 0) {
            delete file;
            file = 0;
        }
    }
    entryCount = 0;
    lock->Unlock();
}



