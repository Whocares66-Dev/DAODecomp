// Candidate for 0x007C9580 ExploredAreaMap::Init.
#include <string.h>

void __cdecl operator_delete(void* p);
void* __cdecl operator_new(unsigned int size);

class ExploredAreaMap {
public:
    float left;
    float bottom;
    float right;
    float top;
    unsigned char* bits;
    int bitsSize;
    int width;
    int height;
    int lastCellX;
    int lastCellY;
    void Init(float p1, float p2, float p3, float p4);
};

// FUNCTION: 0x007C9580
void ExploredAreaMap::Init(float p1, float p2, float p3, float p4)
{
    left = p1;
    bottom = p4;
    lastCellX = -1;
    lastCellY = -1;
    right = p3;
    top = p2;
    width = (int)((p3 - p1) / 6.0);
    height = (int)((p2 - p4) / 6.0);
    bitsSize = (width * height) / 8 + 1;
    if (bits != 0) {
        operator_delete(bits);
        bits = 0;
    }
    bits = (unsigned char*)operator_new(bitsSize);
    memset(bits, 0, bitsSize);
}
