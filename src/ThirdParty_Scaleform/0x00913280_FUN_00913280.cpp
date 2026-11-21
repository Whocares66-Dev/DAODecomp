#include <string.h>

class GFile
{
public:
    virtual void vf00();
    virtual const char* GetFilePath();
    virtual void vf08();
    virtual void vf0C();
    virtual int Tell();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual int Read(unsigned char* buf, int numBytes);
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual int Seek(int offset, int origin);
};

int __stdcall FUN_0090F000(const char* a, const char* b);

// Detects file format (SWF/GFX/JPEG/PNG/GIF/DDS/TGA) from GFile header bytes and extension.
// FUNCTION: 0x00913280
int FUN_00913280(GFile* file)
{
    if (file == 0)
        return 0;

    int pos = file->Tell();
    int format = 1;
    unsigned char buf[4] = { 0, 0, 0, 0 };
    if (file->Read(buf, 4) <= 0)
        return 1;

    switch (buf[0])
    {
    case 'C':
    case 'F':
        if (buf[1] == 'W')
        {
            if (buf[2] == 'S')
                format = 2;
        }
        else if (buf[1] == 'F' && buf[2] == 'X')
        {
            format = 3;
        }
        break;
    case 0xFF:
        if (buf[1] == 0xD8)
            format = 10;
        break;
    case 0x89:
        if (buf[1] == 'P' && buf[2] == 'N' && buf[3] == 'G')
            format = 11;
        break;
    case 'G':
        if (buf[1] == 'I')
        {
            if (buf[2] == 'F' && buf[3] == '8')
                format = 12;
        }
        else if (buf[1] == 'F' && buf[2] == 'X')
        {
            format = 3;
        }
        break;
    case 'D':
        if (buf[1] == 'D' && buf[2] == 'S')
            format = 14;
        break;
    }

    file->Seek(pos, 0);

    if (format == 1)
    {
        const char* path = file->GetFilePath();
        if (path != 0)
        {
            const char* ext = strrchr(path, '.');
            if (FUN_0090F000(ext, ".tga") == 0)
                format = 13;
        }
    }

    return format;
}
