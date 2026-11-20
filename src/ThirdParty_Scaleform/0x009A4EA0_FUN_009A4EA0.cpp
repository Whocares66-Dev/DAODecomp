// Candidate for 0x009A4EA0 FUN_009A4EA0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <string.h>
#pragma intrinsic(strcmp)

// Forwards to the base class's vfunction5 when the property name is neither "width" nor "height".
class GASObject {
public:
    bool vfunction5(int param_1, int* param_2, unsigned char* param_3, unsigned char* param_4);
};

class GASBitmapData : public GASObject {
public:
    bool vfunction5(int param_1, int* param_2, unsigned char* param_3, unsigned char* param_4);
};

// FUNCTION: 0x009A4EA0
bool GASBitmapData::vfunction5(int param_1, int* param_2, unsigned char* param_3, unsigned char* param_4)
{
    const char* name = *(const char**)*param_2;
    if (strcmp(name, "width") == 0 || strcmp(name, "height") == 0) {
        return true;
    }
    return GASObject::vfunction5(param_1, param_2, param_3, param_4);
}
