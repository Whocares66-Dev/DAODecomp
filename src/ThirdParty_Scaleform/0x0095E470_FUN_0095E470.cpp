#include <windows.h>
class GFxFontData {
public:
    int pad0[14];
    unsigned* values;
    unsigned count;
    float vfunction12(unsigned index);
};
extern float DAT_00B4CC88;
// FUNCTION: 0x0095E470
float GFxFontData::vfunction12(unsigned index)
{
    if (index != 0xffffffff && count != 0) {
        if (index < count) return (float)((unsigned short*)values)[index * 6 + 5] / 20.0f;
        return 0.0f;
    }
    return DAT_00B4CC88;
}
