#include <string.h>
namespace ECFileAccess {
class JPGFileAccess {
public:
    unsigned char ReadExifSoftwareTag(void* p, unsigned int a, unsigned int b);
    char pad0[0x48];
    unsigned char isDragonAgeImage;
};
}
// FUNCTION: 0x004E2A10
unsigned char ECFileAccess::JPGFileAccess::ReadExifSoftwareTag(void* p, unsigned int a, unsigned int b)
{
    isDragonAgeImage = 0;
    if (memcmp((char*)p + a, "Dragon Age: Origins", b) == 0)
        isDragonAgeImage = 1;
    return isDragonAgeImage;
}

