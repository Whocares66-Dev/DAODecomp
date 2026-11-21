#pragma once

#include <windows.h>
#ifdef CreateDirectory
#undef CreateDirectory
#endif

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int rfind(const wchar_t* s) const;
    wstring substr(unsigned int off, unsigned int count) const;
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned int size;
    union { unsigned int capacity; unsigned int res; };
};
}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();  // slot 0, 0x004C8E10
    unsigned int Tell();
    FileAccess(void* path, unsigned int access, unsigned int disposition, int accessHint);
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
    unsigned int Size();
    int Truncate();
    DWORD Read(void* buf, unsigned int size, unsigned int count);
    unsigned int Write(void* buffer, unsigned int elementSize, unsigned int count);
    bool WriteUtf16Bom();
    bool Flush();
    bool BeginDirectoryWatch(unsigned int bufferSize);
    void* PollDirectoryChanges(unsigned int* sizeInOut);
    void EndDirectoryWatch();
    FileAccess(std::wstring& path, unsigned int access, unsigned int disposition, int accessHint);
    unsigned int WriteWString(const std::wstring& s, unsigned int count);
    void* handle;  // +0x4 own, 22 files; also: HANDLE handle (base-of-matched, 3 files), int unk4 (used, 2 files)
    union {
        OVERLAPPED ov[2];
        int pad[0x0a];
        struct { char pad8[0x10]; unsigned int unk18; char pad1c[0x10]; void* unk2C; };
    };
    union { void* events[2]; struct { void* unk30; void* unk34; }; };
    union { void* bufs[2]; struct { void* p38; void* p3c; }; struct { unsigned int unk38; unsigned int unk3C; }; };
    union { unsigned int bufferSize; unsigned int unk40; };
    union { int index; unsigned int unk44; };
};
}

