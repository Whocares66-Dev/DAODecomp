#include <xmmintrin.h>
#include <wchar.h>
#pragma intrinsic(wcscmp)

class Stub {
public:
    wchar_t* GetDword_0x20();
    wchar_t* GetDword_0x20_1();
    wchar_t* GetDword_0x20_2();
    wchar_t* GetDword_0x20_3();
};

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
    bool operator<(void* other);
};
}

// FUNCTION: 0x00565D60
bool GraphicsStructures::ExportValue::operator<(void* other)
{
    wchar_t* pwVar2;
    wchar_t* pwVar3;
    switch (((ExportValue*)other)->valueType) {
    case 0:
        pwVar3 = ((Stub*)other)->GetDword_0x20();
        break;
    case 1:
        pwVar3 = ((Stub*)other)->GetDword_0x20_1();
        break;
    case 2:
        pwVar3 = ((Stub*)other)->GetDword_0x20_2();
        break;
    case 3:
        pwVar3 = ((Stub*)other)->GetDword_0x20_3();
        break;
    default:
        pwVar3 = L"";
    }
    switch (valueType) {
    case 0:
        pwVar2 = ((Stub*)this)->GetDword_0x20();
        break;
    case 1:
        pwVar2 = ((Stub*)this)->GetDword_0x20_1();
        break;
    case 2:
        pwVar2 = ((Stub*)this)->GetDword_0x20_2();
        break;
    case 3:
        pwVar2 = ((Stub*)this)->GetDword_0x20_3();
        break;
    default:
        pwVar2 = L"";
    }
    return wcscmp(pwVar2, pwVar3) < 0;
}
