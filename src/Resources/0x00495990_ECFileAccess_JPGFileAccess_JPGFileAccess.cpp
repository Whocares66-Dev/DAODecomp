#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"

namespace ECFileAccess {
class JPGFileAccess : public FileAccess {
public:
    virtual ~JPGFileAccess();
    unsigned char isDragonAgeImage;
    char pad1[0x4C - 0x49];
    ImageTextInfo imageText;
    ECBase::ECString name;
};
}

// FUNCTION: 0x00495990
ECFileAccess::JPGFileAccess::~JPGFileAccess()
{
    imageText.entries.clear();
}
