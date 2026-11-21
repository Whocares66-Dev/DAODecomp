#include <windows.h>
#include <string.h>

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    unsigned int size;
    unsigned int capacity;
};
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
class FileAccess {
public:
    virtual ~FileAccess();
    HANDLE handle;
    unsigned int Size();
    unsigned long Seek(unsigned char origin, __int64 distance);
    DWORD Read(void* buf, unsigned int size, unsigned int count);
    unsigned int Write(void* buffer, unsigned int elementSize, unsigned int count);
};

class JPGFileAccess : public FileAccess {
public:
    virtual ~JPGFileAccess();
    char pad0[0x48 - 0x08];
    unsigned char isDragonAgeImage;
    static unsigned int s_exifTemplate;
    bool WriteExif(void* arg);
    void SerializeScreenshotInfo(void* arg, std::wstring* out);
    void PatchExifTemplate(int arg);
};
}

void* operator_new(unsigned int size);
void operator_delete(void* p);

// FUNCTION: 0x004E2D30
bool ECFileAccess::JPGFileAccess::WriteExif(void* arg)
{
    void* a = arg;
    if (handle == (HANDLE)-1) {
        return false;
    }
    std::wstring info;
    SerializeScreenshotInfo(a, &info);
    unsigned int sz = info.size * 2;
    PatchExifTemplate(sz);
    unsigned int fileSize = Size();
    unsigned int writeLen = fileSize;
    unsigned char* buffer;
    Seek(DAT_00af0460, 0);
    unsigned char flag = isDragonAgeImage;
    if (flag == 0) {
        buffer = (unsigned char*)operator_new(fileSize + sz + 0x5e);
        Read(buffer + sz + 0x5e, fileSize, 1);
    } else {
        unsigned char hdr[6];
        Read(hdr, 6, 1);
        unsigned short len = (unsigned short)((unsigned short)(hdr[4] << 8) + hdr[5]);
        fileSize = fileSize - len;
        buffer = (unsigned char*)operator_new(fileSize + sz + 0x60);
        Seek(DAT_00af0460, (int)len);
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

    const void* src = info.storage.ptr; if (info.capacity < 8) src = &info.storage;
    memcpy(buffer + 0x60, src, sz);
    Seek(DAT_00af0460, 0);
    Write(buffer, writeLen + 0x5e + sz, 1);
    operator_delete(buffer);
    return true;
}




