#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

namespace Math {

}

namespace ECBase {
template <class T>
struct ECDynArray {
    static ECDynArray s_default;
};
}

class SpeedTree {
public:
    static void __cdecl GetInstanceLeafAngles(void* instance, void** outData, unsigned int* outSize);
};

// FUNCTION: 0x0052ED30
void __cdecl SpeedTree::GetInstanceLeafAngles(void* instance, void** outData, unsigned int* outSize)
{
    char* inst = (char*)instance;
    int t = *(int*)(inst + 0x128);
    t = (t + 0x11) << 4;
    t += *(int*)(*(int*)(inst + 0x10) + 0xf8);
    int* e = (int*)t;
    void* data;
    if (e[1] != 0 && (e[2] - e[1]) >> 4 != 0) {
        int n = (e[2] - e[1]) >> 4;
        if (!((unsigned int)0 < (unsigned int)n)) {
            _invalid_parameter_noinfo();
        }
        data = (void*)e[1];
    } else {
        data = &ECBase::ECDynArray<Math::VectorUA4f>::s_default;
    }
    *outData = data;
    *outSize = 0x140;
}
