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
    HANDLE handle;                                 // +0x04
    OVERLAPPED ov[2];                              // +0x08
    HANDLE events[2];                              // +0x30
    void *bufs[2];                                 // +0x38
    unsigned int bufferSize;                       // +0x40
    int index;                                     // +0x44
};
} // namespace ECFileAccess
