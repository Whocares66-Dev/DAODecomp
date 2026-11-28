#include "ECFileAccess/PNGFileAccess.h"
#include <string.h>

extern unsigned char DAT_00AF0460, DAT_00AF0461, DAT_00AF0462;
extern unsigned char DAT_00B58CE4[], DAT_00B58CEC[];

// FUNCTION: 0x00720750
ECFileAccess::PNGFileAccess::~PNGFileAccess()
{
}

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
    if (handle != (void *)-1 && descriptionWritten == 0)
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
        Write(DAT_00B58CEC, 0x36, 1);
        Write(buf, 0xc, 1);
        descriptionWritten = 1;
        Seek(DAT_00AF0460, (long)distance, 0);
    }
}

// FUNCTION: 0x00A39720
void ECFileAccess::PNGFileAccess::ReadDescriptionChunk()
{
    unsigned char buf[8];
    descriptionWritten = 0;
    if (handle == (void *)-1)
        return;
    unsigned int pos = Tell();
    Seek(DAT_00AF0460, 0, 0);
    Read(buf, 8, 1);
    if (!memcmp(DAT_00B58CE4, buf, 8))
    {
        unsigned char *data = (unsigned char *)::operator new(46);
        unsigned int n = Read(buf, 4, 2);
        while (n > 0)
        {
            int len = (((buf[0] * 256 + buf[1]) * 256 + buf[2]) * 256 + buf[3]) + 4;
            if (len == 46 && !memcmp(buf + 4, "bwDADescription", 4))
            {
                Read(data, 46, 1);
                if (!memcmp(data, "Description", 46))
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
ECFileAccess::PNGFileAccess::PNGFileAccess(void *a1, void *a2, void *a3, void *a4)
    : FileAccess(a1, (unsigned int)a2, (unsigned int)a3, (int)a4)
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
    if (memcmp(DAT_00B58CE4, chunk, 8) == 0 && Read(chunk, 4, 2) > 0)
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
    if (handle != (void *)-1 && descriptionWritten != 0)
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
            char *buf = (char *)::operator new(size + 1);
            Read(buf, size, 1);
            buf[size] = 0;
            unsigned int keywordLength = keyword.size();
            {
                ECBase::ECString tmp(buf + keywordLength + 1);
                out->operator=(tmp);
            }
            result = true;
        }
    }
    Seek(DAT_00AF0460, savedPos, 0);
    return result;
}
