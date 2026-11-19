#include <xmmintrin.h>

namespace GraphicsStructures {
class ExportValue {
public:
    __m128 row;
    float* target;          // +0x10
    int pad1;
    int unk18;
    int unk1C;
    wchar_t* name;          // +0x20
    int pad2;
    unsigned int valueType; // +0x28
    int pad3;
    void* GetValuePointer();
};
}

// FUNCTION: 0x00571540
void* GraphicsStructures::ExportValue::GetValuePointer()
{
    switch (valueType) {
    case 0:
        return target;
    case 1:
        return target;
    case 2:
        return target;
    case 3:
        return target;
    default:
        return 0;
    }
}
