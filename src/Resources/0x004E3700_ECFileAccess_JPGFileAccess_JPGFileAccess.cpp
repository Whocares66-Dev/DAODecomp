#include <windows.h>
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/ImageTextInfo.h"  // verified class header (tools/adopt.py)

namespace ECFileAccess {
class JPGFileAccess : public FileAccess {
public:
    JPGFileAccess(void* path, void* b, void* c, void* d);
    virtual ~JPGFileAccess();
    void ReadExif();
    unsigned char isDragonAgeImage;
    char pad1[0x4C - 0x49];
    ImageTextInfo imageText;
    ECBase::ECString name;
};
}

// FUNCTION: 0x004E3700
ECFileAccess::JPGFileAccess::JPGFileAccess(void* path, void* b, void* c, void* d)
    : FileAccess(*(ECBase::ECString*)path, (unsigned int)b, (unsigned int)c, (int)d), isDragonAgeImage(0), imageText(ECBase::ECString())
{
    name = *(ECBase::ECString*)path;
    ReadExif();
}
