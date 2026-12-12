#include "PCH/ResourcesPCH.h"
#include "ECFileAccess/PNGFileAccess.h"
#include <string.h>

extern const unsigned char DAT_00AF0460;
extern const unsigned char DAT_00AF0461;
extern const unsigned char DAT_00AF0462;
extern const unsigned char s_pngSignature[8];
extern const unsigned char s_pngScreenshotTagChunk[0x36];

// FUNCTION: 0x00A39560
void ECFileAccess::PNGFileAccess::BuildCrcTable()
{
    unsigned int n = 0;
    do
    {
        unsigned int c = n >> 1;
        if (n & 1)
        {
            c ^= 0xedb88320;
        }
        if (c & 1)
        {
            c = (c >> 1) ^ 0xedb88320;
        }
        else
        {
            c = c >> 1;
        }
        if (c & 1)
        {
            c = (c >> 1) ^ 0xedb88320;
        }
        else
        {
            c = c >> 1;
        }
        if (c & 1)
        {
            c = (c >> 1) ^ 0xedb88320;
        }
        else
        {
            c = c >> 1;
        }
        if (c & 1)
        {
            c = (c >> 1) ^ 0xedb88320;
        }
        else
        {
            c = c >> 1;
        }
        if (c & 1)
        {
            c = (c >> 1) ^ 0xedb88320;
        }
        else
        {
            c = c >> 1;
        }
        if (c & 1)
        {
            c = (c >> 1) ^ 0xedb88320;
        }
        else
        {
            c = c >> 1;
        }
        if (c & 1)
        {
            c = (c >> 1) ^ 0xedb88320;
        }
        else
        {
            c = c >> 1;
        }
        crcTable[n] = c;
        n = n + 1;
    } while ((int)n < 256);
}

// FUNCTION: 0x00A39600
unsigned int ECFileAccess::PNGFileAccess::ComputeCrc(unsigned char *data, unsigned int length)
{
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    if (length > 0)
    {
        do
        {
            crc = (crc >> 8) ^ crcTable[(data[i] ^ crc) & 0xff];
            i = i + 1;
        } while (i < length);
    }
    return ~crc;
}

// FUNCTION: 0x00A39650
void ECFileAccess::PNGFileAccess::WriteDescriptionAndEndChunks()
{
    if (handle != INVALID_HANDLE_VALUE && descriptionWritten == 0)
    {
        unsigned char buf[12];
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        buf[4] = 0x49;
        buf[5] = 0x45;
        buf[6] = 0x4e;
        buf[7] = 0x44;
        buf[8] = 0xae;
        buf[9] = 0x42;
        buf[10] = 0x60;
        buf[11] = 0x82;
        unsigned int distance = Tell();
        Seek(DAT_00AF0462, -12, -1);
        Write(s_pngScreenshotTagChunk, sizeof(s_pngScreenshotTagChunk), 1);
        Write(buf, 0xc, 1);
        descriptionWritten = 1;
        Seek(DAT_00AF0460, distance, 0);
    }
}

// FUNCTION: 0x00A39720
void ECFileAccess::PNGFileAccess::ReadDescriptionChunk()
{
    static const unsigned char *const screenshotType = s_pngScreenshotTagChunk + 4;
    static const unsigned char *const screenshotData = s_pngScreenshotTagChunk + 8;
    static const unsigned int screenshotDataSize = sizeof(s_pngScreenshotTagChunk) - 8;

    unsigned char buf[8];
    descriptionWritten = 0;
    if (handle == INVALID_HANDLE_VALUE)
        return;
    unsigned int pos = Tell();
    Seek(DAT_00AF0460, 0, 0);
    Read(buf, 8, 1);
    if (!memcmp(s_pngSignature, buf, 8))
    {
        void *data = ::operator new(screenshotDataSize);
        unsigned int n = Read(buf, 4, 2);
        while (n > 0)
        {
            unsigned int len = (((buf[0] * 256u + buf[1]) * 256u + buf[2]) * 256u + buf[3]) + 4;
            if (len == screenshotDataSize && !memcmp(buf + 4, screenshotType, 4))
            {
                Read(data, screenshotDataSize, 1);
                if (!memcmp(data, screenshotData, screenshotDataSize))
                    descriptionWritten = 1;
                break;
            }
            Seek(DAT_00AF0461, len, 0);
            n = Read(buf, 4, 2);
        }
        ::operator delete(data);
    }
    Seek(DAT_00AF0460, pos, 0);
}

// FUNCTION: 0x00A39A00
ECFileAccess::PNGFileAccess::PNGFileAccess(const ECBase::ECString &path, unsigned int access, unsigned int disposition,
                                           int accessHint)
    : FileAccess(path, access, disposition, accessHint)
{
    BuildCrcTable();
    ReadDescriptionChunk();
}

// FUNCTION: 0x00A39A80
bool ECFileAccess::PNGFileAccess::FindTextChunk(const ECBase::ECString &keyword, unsigned int *outOffset)
{
    unsigned char chunk[8];
    unsigned int startPos = Tell();
    Seek(DAT_00AF0460, 0, 0);
    Read(chunk, 8, 1);
    if (memcmp(s_pngSignature, chunk, 8) == 0 && Read(chunk, 4, 2) > 0)
    {
        unsigned char tag[4] = {'t', 'E', 'X', 't'};
        do
        {
            unsigned int size = ((chunk[0] * 256u + chunk[1]) * 256u + chunk[2]) * 256u + chunk[3];
            if (memcmp(chunk + 4, tag, 4) == 0)
            {
                unsigned char *data = static_cast<unsigned char *>(::operator new(size));
                Read(data, size, 1);
                if (memcmp(data, keyword.ToNarrow().c_str(), keyword.size()) == 0 && data[keyword.size()] == 0)
                {
                    *outOffset = Tell() + (-8 - size);
                    ::operator delete(data);
                    Seek(DAT_00AF0460, startPos, 0);
                    return true;
                }
                ::operator delete(data);
                Seek(DAT_00AF0461, 4, 0);
            }
            else
            {
                Seek(DAT_00AF0461, size + 4, 0);
            }
        } while (Read(chunk, 4, 2) > 0);
    }
    *outOffset = Size();
    Seek(DAT_00AF0460, startPos, 0);
    return false;
}

// FUNCTION: 0x00A39E20
bool ECFileAccess::PNGFileAccess::ReadTextChunk(const ECBase::ECString &keyword, ECBase::ECString *out)
{
    bool result = false;
    unsigned int savedPos = Tell();
    if (handle != INVALID_HANDLE_VALUE && descriptionWritten != 0)
    {
        unsigned int offset = 0;
        if (FindTextChunk(keyword, &offset) == true)
        {
            Seek(DAT_00AF0460, offset, 0);
            unsigned char hdr[8];
            Read(hdr, 8, 1);
            unsigned int size = hdr[0];
            size = (size << 8) + hdr[1];
            size = (size << 8) + hdr[2];
            size = (size << 8) + hdr[3];
            char *buf = static_cast<char *>(::operator new(size + 1));
            Read(buf, size, 1);
            buf[size] = 0;
            unsigned int keywordLength = keyword.size();
            {
                ECBase::ECString tmp(buf + keywordLength + 1);
                *out = tmp;
            }
            result = true;
        }
    }
    Seek(DAT_00AF0460, savedPos, 0);
    return result;
}

// FUNCTION: 0x00A39F80
void ECFileAccess::PNGFileAccess::WriteTextChunk(const ECBase::ECString &key, const ECBase::ECString &value)
{
    unsigned int savedPosition = Tell();
    Seek(DAT_00AF0460, 0, 0);
    int valueLen = value.GetLength();
    int keyLen = key.GetLength();
    if (handle != INVALID_HANDLE_VALUE && descriptionWritten == 1)
    {
        unsigned int readOffset;
        unsigned int writeSize;
        unsigned int moveDestination;
        unsigned int readSize;
        unsigned int moveSize;
        unsigned int moveSource;
        unsigned char moveTail = 0;
        readOffset = moveSource = 0;
        if (FindTextChunk(key, &readOffset) == 1)
        {
            Seek(DAT_00AF0460, readOffset, moveSource);
            signed char hdr[8];
            Read(hdr, 8, 1);
            int chunkLen = hdr[0];
            chunkLen = (chunkLen << 8) + hdr[1];
            chunkLen = (chunkLen << 8) + hdr[2];
            chunkLen = (chunkLen << 8) + hdr[3];
            int sizeChange = keyLen - chunkLen + 1 + valueLen;
            readSize = Size();
            readSize -= readOffset;
            moveSize = readSize - chunkLen - 8;
            moveSource = chunkLen + 8;
            moveDestination = sizeChange + moveSource;
            writeSize = sizeChange + readSize;
            readOffset = 0;
            if (sizeChange != 0)
            {
                moveTail = 1;
            }
        }
        else
        {
            moveSize = 12;
            readSize = moveSize;
            moveDestination = keyLen + 1 + valueLen + moveSize;
            readOffset = moveDestination;
            writeSize = moveDestination + readSize;
        }
        unsigned char *buffer = new unsigned char[writeSize];
        LARGE_INTEGER tailDistance;
        tailDistance.QuadPart = -(int)readSize;
        Seek(DAT_00AF0462, tailDistance.LowPart, tailDistance.HighPart);
        Read(buffer + readOffset, readSize, 1);
        if (moveTail == 1)
        {
            memmove(buffer + moveDestination, buffer + moveSource, moveSize);
        }
        buffer[keyLen + 8] = 0;
        buffer[3] = (unsigned char)(valueLen + keyLen + 1);
        buffer[2] = (unsigned char)((unsigned int)(keyLen + 1 + valueLen) >> 8);
        buffer[1] = (unsigned char)((unsigned int)(keyLen + 1 + valueLen) >> 16);
        buffer[0] = (unsigned char)((unsigned int)(keyLen + 1 + valueLen) >> 24);
        unsigned char *afterKey = buffer + keyLen;
        memcpy(buffer + 4, "tEXt", 4);
        memcpy(buffer + 8, key.ToNarrow().c_str(), keyLen);
        memcpy(afterKey + 9, value.ToNarrow().c_str(), valueLen);
        unsigned int crc = ComputeCrc(buffer + 4, keyLen + 5 + valueLen);
        memcpy(afterKey + 9 + valueLen, &crc, sizeof(crc));
        Seek(DAT_00AF0462, tailDistance.LowPart, tailDistance.HighPart);
        Write(buffer, writeSize, 1);
        Truncate();
        delete[] buffer;
    }
    Seek(DAT_00AF0460, savedPosition, 0);
}

extern const unsigned char s_pngSignature[8] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};

extern const unsigned char s_pngScreenshotTagChunk[0x36] = {
    0x00, 0x00, 0x00, 0x2A, 0x62, 0x77, 0x44, 0x41, 0x44, 0x65, 0x73, 0x63, 0x72, 0x69, 0x70, 0x74, 0x69, 0x6F,
    0x6E, 0x00, 0x44, 0x72, 0x61, 0x67, 0x6F, 0x6E, 0x20, 0x41, 0x67, 0x65, 0x3A, 0x20, 0x4F, 0x72, 0x69, 0x67,
    0x69, 0x6E, 0x73, 0x20, 0x53, 0x63, 0x72, 0x65, 0x65, 0x6E, 0x73, 0x68, 0x6F, 0x74, 0x24, 0x2F, 0x10, 0xFB};
