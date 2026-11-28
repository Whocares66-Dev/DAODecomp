#pragma once

#include <windows.h>
#ifdef CreateDirectory
#undef CreateDirectory
#endif

namespace ECBase
{
class ECString;
}

namespace ECFileAccess
{
class FileAccess
{
  public:
    virtual ~FileAccess(); // slot 0, 0x004C8E10
    unsigned int Tell();
    FileAccess(void *path, unsigned int access, unsigned int disposition, int accessHint);
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
    unsigned int Size();
    int Truncate();
    DWORD Read(void *buf, unsigned int size, unsigned int count);
    unsigned int Write(void *buffer, unsigned int elementSize, unsigned int count);
    bool WriteUtf16Bom();
    bool Flush();
    bool BeginDirectoryWatch(unsigned int bufferSize);
    void *PollDirectoryChanges(unsigned int *sizeInOut);
    void EndDirectoryWatch();
    FileAccess(ECBase::ECString &path, unsigned int access, unsigned int disposition, int accessHint); // 0x004C9170
    unsigned int WriteWString(const ECBase::ECString &s,
                              unsigned int count); // 0x004C9300
    void *handle;                                  // +0x4 own, 22 files; also: HANDLE handle (base-of-matched, 3
                                                   // files), int unk4 (used, 2 files)
    union {
        OVERLAPPED ov[2];
        int pad[0x0a];
        struct
        {
            int pad8[4];
            unsigned int unk18;
            int pad1c[4];
            void *unk2C;
        };
    };
    union {
        void *events[2];
        struct
        {
            void *unk30;
            void *unk34;
        };
    };
    union {
        void *bufs[2];
        struct
        {
            void *p38;
            void *p3c;
        };
        struct
        {
            unsigned int unk38;
            unsigned int unk3C;
        };
    };
    union {
        unsigned int bufferSize;
        unsigned int unk40;
    };
    union {
        int index;
        unsigned int unk44;
    };
};
} // namespace ECFileAccess
