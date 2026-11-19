#include <windows.h>

class CNetLayerInternal {
public:
    int unk0;
    int unk4;
    int unk8;
    char pad0[0x18];
    unsigned int udpPort;
    unsigned int GetBoundPort(int kind);
};

// FUNCTION: 0x00A40900
unsigned int CNetLayerInternal::GetBoundPort(int kind)
{
    unsigned int result = 0xffffffff;
    if (kind == 1 && unk8 != (int)0xffffffff) {
        result = udpPort;
    }
    return result;
}
