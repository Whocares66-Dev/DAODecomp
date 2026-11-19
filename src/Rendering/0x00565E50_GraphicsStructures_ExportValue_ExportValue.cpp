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
    int pad2[2];
    unsigned int valueType; // +0x28
    int pad3;
    ExportValue(void* source);
    void Init2(void* source, wchar_t* name);
};
}

// FUNCTION: 0x00565E50
void GraphicsStructures::ExportValue::Init2(void* source, wchar_t* name)
{
    this->ExportValue::ExportValue(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    row = *(const __m128*)source;
}
