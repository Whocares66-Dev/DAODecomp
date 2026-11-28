#include <stdio.h>
#include "NXU/TiXmlString.h"

namespace NXU
{
struct NXU_FILE;
}
unsigned int FUN_008C1A20(void *, unsigned int, unsigned int, NXU::NXU_FILE *);

namespace NXU
{

class TiXmlParsingData;
int nxu_ftell(NXU_FILE *f);
int nxu_fseek(NXU_FILE *f, int off, int whence);

class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print(FILE *cfile, int depth);
    virtual const char *Parse(const char *p, TiXmlParsingData *data, int enc);
    void Clear();
};

class TiXmlDocument : public TiXmlNode
{
  public:
    bool LoadFile(NXU_FILE *f, int enc);
    void SetError(int err, const char *loc, TiXmlParsingData *data, int enc);
    int row, col;
    char pad0[0x20];
    bool error;
};

} // namespace NXU

// FUNCTION: 0x008D68C0
bool NXU::TiXmlDocument::LoadFile(NXU_FILE *file, int enc)
{
    if (!file)
    {
        SetError(2, 0, 0, 0);
        return false;
    }
    Clear();
    row = col = -1;
    nxu_fseek(file, 0, 2);
    int length = nxu_ftell(file);
    nxu_fseek(file, 0, 0);
    if (length == 0)
    {
        SetError(13, 0, 0, 0);
        return false;
    }
    TiXmlString data;
    data.reserve(length);
    char *buf = (char *)::operator new(length + 1);
    buf[0] = 0;
    if (FUN_008C1A20(buf, length, 1, file) != 1)
    {
        SetError(2, 0, 0, 0);
        return false;
    }
    const char *lastPos = buf;
    const char *p = buf;
    buf[length] = 0;
    while (*p)
    {
        if (*p == '\n')
        {
            data.append(lastPos, (unsigned)(p - lastPos + 1));
            p++;
            lastPos = p;
        }
        else if (*p == '\r')
        {
            if (p - lastPos > 0)
                data.append(lastPos, (unsigned)(p - lastPos));
            char nl = '\n';
            data.append(&nl, 1);
            if (p[1] == '\n')
            {
                p += 2;
                lastPos = p;
            }
            else
            {
                p++;
                lastPos = p;
            }
        }
        else
        {
            p++;
        }
    }
    if (p - lastPos)
        data.append(lastPos, (unsigned)(p - lastPos));
    ::operator delete(buf);
    Parse(data.data(), 0, enc);
    if (error)
        return false;
    return true;
}
