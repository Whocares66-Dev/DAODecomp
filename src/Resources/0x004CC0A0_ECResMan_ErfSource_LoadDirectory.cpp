#include "ECResMan/ResourceSource.h" // verified class header (tools/adopt.py)
// FileAccess declares its own wide-string layout alongside the VC8 typedef.
#define wstring FileAccessWideString
#include "ECFileAccess/FileAccess.h"
#undef wstring
namespace ECResMan
{

class ErfSource : public ResourceSource
{
  public:
    virtual ~ErfSource();
    bool ReadHeader(unsigned int *outCount, unsigned int *outUnused, unsigned short *outFlags);
    bool ReadDirectory(unsigned int count, std::wstring *entries);
    unsigned int LoadDirectory();

    char pad2[0xb8 - 0x8c];
    ECFileAccess::FileAccess *file;
    char pad3[0xf0 - 0xbc];
    std::wstring *entries;
    char pad4[0x108 - 0xf4];
    unsigned int unk108;
    unsigned short unk10c;
};

} // namespace ECResMan

// FUNCTION: 0x004CC0A0
unsigned int ECResMan::ErfSource::LoadDirectory()
{
    unsigned int count = 0;
    std::wstring *ptr = 0;
    bool ok = ReadHeader(&count, &unk108, &unk10c);
    if (ok == 1)
    {
        ptr = new std::wstring[count];
        entries = ptr;
        if (ptr != 0)
        {
            bool r = ReadDirectory(count, ptr);
            if (r == 1)
                open = r;
        }
    }
    if (open == false && file != 0)
    {
        delete file;
        file = 0;
    }
    return count;
}
