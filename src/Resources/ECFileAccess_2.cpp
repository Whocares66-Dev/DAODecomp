#include <windows.h>
#include "ECBase/ECString.h"
#include <string.h>
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/FileAccess.h"

namespace Stub {
class Services {
public:
    unsigned int GetDword_0x18();
};
}

extern Stub::Services* g_services;

namespace ECFileAccess {
namespace Aliases {
unsigned int Get();
}
}

// best attempt, score 8 (0 = match), Claude Haiku 5.5: Bytes all match (0 differ); score 8 is only the name checks: (1) 2 reference notes say the kernel32 DeleteFileW call is WRONG-named although the address is right; (2) the address library names this function ECFileAccess::DeleteFileA (mangled ?DeleteFileA@ECFileAccess@@SA_NPAX@Z) while the packet says DeleteFile. Code: static bool ECFileAccess::DeleteFile(void*) with if (x[+0x18] >= 8) {if (DeleteFileW(*(LPCWSTR*)(p+4))) return true; return false;} then the same with DeleteFileW(p+4). NAME: 0x004C8F60 library name DeleteFileA may be wrong or need the W/A convention explained; I did not rename to DeleteFileA in the final version (the copy in scratch currently uses DeleteFileA).

namespace ECFileAccess {
bool DeleteFileA(void* path);
}

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& path, bool recursive);
}

namespace ECFileAccess {
bool FindFiles(void* a, const ECBase::ECString& pattern, void* b, void* c);
bool FindAllFiles(void* a, void* b, void* c);
}

extern unsigned char DAT_00af0460;
extern unsigned int DAT_00af10c0;
extern unsigned int DAT_00af10c4;
extern unsigned int DAT_00af10c8;
extern unsigned int DAT_00af10cc;
extern unsigned int DAT_00af10d0;
extern unsigned int DAT_00bf4ab2;


struct ExifHead48 {
    unsigned int d[12];
};
struct ExifTail24 {
    unsigned int d[6];
};

namespace ECFileAccess {
class JPGFileAccess : public FileAccess {
public:
    virtual ~JPGFileAccess();
    unsigned char isDragonAgeImage;
    static unsigned int s_exifTemplate;
    bool WriteExif(void* arg);
    void SerializeScreenshotInfo(void* arg, ECBase::ECString* out);
    void PatchExifTemplate(int arg);
};
}

namespace ECFileAccess {
class PNGFileAccess : public FileAccess {
public:
    bool FindTextChunk(void* keyString, unsigned int* outOffset);
    bool ReadTextChunk(void* keyword, ECBase::ECString* out);
    int pad0[(0x448 - sizeof(FileAccess)) / 4];
    unsigned char descriptionWritten;
};
}

extern unsigned char DAT_00AF0460;

// From src/Resources/0x004C0010_ECFileAccess_Aliases_Get.cpp
// FUNCTION: 0x004C0010
unsigned int ECFileAccess::Aliases::Get()
{
    Stub::Services* s = g_services;
    if (s != 0) {
        return s->GetDword_0x18();
    }
    return 0;
}

// From src/Resources/0x004C8F60_ECFileAccess_DeleteFile.cpp
// FUNCTION: 0x004C8F60
bool ECFileAccess::DeleteFileA(void* path)
{
    if (*(unsigned int*)((char*)path + 0x18) >= 8) {
        if (DeleteFileW(*(LPCWSTR*)((char*)path + 4)))
            return true;
        return false;
    }
    if (DeleteFileW((LPCWSTR)((char*)path + 4)))
        return true;
    return false;
}

// From src/Resources/0x004C9010_ECFileAccess_CreateDirectory.cpp
// FUNCTION: 0x004C9010
bool __cdecl ECFileAccess::CreateDirectory(const ECBase::ECString& pathRef, bool recursive)
{
    ECBase::ECString* s = const_cast<ECBase::ECString*>(&pathRef);
    if (s->operator==(L".\\")) {
        return false;
    }
    bool bl = true;
    if (!recursive) {
        const wchar_t* p = s->c_str();
        BOOL ok = CreateDirectoryW(p, 0);
        if (ok == 0 && GetLastError() != 0xb7) {
            bl = false;
        }
    } else {
        int idx = s->Find(L"\\", 0);
        if (idx == -1) {
            bl = CreateDirectory(pathRef, false);
        } else {
            if (idx == 0) {
                idx = s->Find(L"\\", 2);
            }
            while (idx != -1) {
                idx = s->Find(L"\\", idx + 1);
                bl = CreateDirectory(s->CheckedSubstring(0, idx), false);
            }
        }
    }
    return bl;
}

// From src/Resources/0x004C9A90_ECFileAccess_FindAllFiles.cpp
// FUNCTION: 0x004C9A90
bool ECFileAccess::FindAllFiles(void* a, void* b, void* c) {
    return FindFiles(a, ECBase::ECString(L"*"), b, c);
}

// From src/Resources/0x004E2D30_ECFileAccess_JPGFileAccess_WriteExif.cpp
// FUNCTION: 0x004E2D30
bool ECFileAccess::JPGFileAccess::WriteExif(void* arg)
{
    void* a = arg;
    if (handle == (HANDLE)-1) {
        return false;
    }
    ECBase::ECString info;
    SerializeScreenshotInfo(a, &info);
    unsigned int sz = info.size() * 2;
    PatchExifTemplate(sz);
    unsigned int fileSize = Size();
    unsigned int writeLen = fileSize;
    unsigned char* buffer;
    Seek(DAT_00af0460, 0, 0);
    unsigned char flag = isDragonAgeImage;
    if (flag == 0) {
        buffer = (unsigned char*)::operator new(fileSize + sz + 0x5e);
        Read(buffer + sz + 0x5e, fileSize, 1);
    } else {
        unsigned char hdr[6];
        Read(hdr, 6, 1);
        unsigned short len = (unsigned short)((unsigned short)(hdr[4] << 8) + hdr[5]);
        fileSize = fileSize - len;
        buffer = (unsigned char*)::operator new(fileSize + sz + 0x60);
        __int64 distance = (int)len;
        Seek(DAT_00af0460, (long)distance, (long)((unsigned __int64)distance >> 32));
        Read(buffer + sz + 0x60, fileSize, 1);
        writeLen = fileSize + 2;
    }
    memcpy(buffer, &s_exifTemplate, 0x32);

    *(unsigned int*)(buffer + 0x32) = DAT_00af10c0;
    *(unsigned int*)(buffer + 0x36) = DAT_00af10c4;
    *(unsigned int*)(buffer + 0x3a) = DAT_00af10c8;
    *(unsigned int*)(buffer + 0x3e) = DAT_00af10cc;
    *(unsigned int*)(buffer + 0x42) = DAT_00af10d0;
    memcpy(buffer + 0x46, &DAT_00bf4ab2, 0x1a);

    const void* src = info.c_str();
    memcpy(buffer + 0x60, src, sz);
    Seek(DAT_00af0460, 0, 0);
    Write(buffer, writeLen + 0x5e + sz, 1);
    ::operator delete(buffer);
    return true;
}

// From src/Resources/0x00A39E20_ECFileAccess_PNGFileAccess_ReadTextChunk.cpp
// FUNCTION: 0x00A39E20
bool ECFileAccess::PNGFileAccess::ReadTextChunk(void* keyword, ECBase::ECString* out) {
    bool result = false;
    unsigned int savedPos = Tell();
    if (handle != (void*)-1 && descriptionWritten != 0) {
        unsigned int offset = 0;
        if (FindTextChunk(keyword, &offset) == true) {
            Seek(DAT_00AF0460, offset, 0);
            unsigned char hdr[8];
            Read(hdr, 8, 1);
            unsigned int size = hdr[0];
            size = (size << 8) + hdr[1];
            size = (size << 8) + hdr[2];
            size = (size << 8) + hdr[3];
            char* buf = (char*)::operator new(size + 1);
            Read(buf, size, 1);
            buf[size] = 0;
            keyword = (void*)*(int*)((char*)keyword + 0x14);
            {
                ECBase::ECString tmp(buf + (int)keyword + 1);
                out->operator=(tmp);
            }
            result = true;
        }
    }
    Seek(DAT_00AF0460, savedPos, 0);
    return result;
}
