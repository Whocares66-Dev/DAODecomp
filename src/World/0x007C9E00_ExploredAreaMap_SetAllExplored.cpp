#include <string.h>

class ExploredAreaMap {
public:
    int pad0[4];
    unsigned char* bits;
    int bitsSize;
    void RequestMaskRepaint();
    void SetAllExplored(unsigned char explored);
};

// FUNCTION: 0x007C9E00
void ExploredAreaMap::SetAllExplored(unsigned char explored)
{
    memset(bits, explored ? 0xff : 0, bitsSize);
    RequestMaskRepaint();
}
