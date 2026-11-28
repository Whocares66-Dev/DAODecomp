#include "GraphicsStructures/ExportValue.h"

class Stub
{
  public:
    wchar_t *GetDword_0x20();
    wchar_t *GetDword_0x20_1();
    wchar_t *GetDword_0x20_2();
    wchar_t *GetDword_0x20_3();
};

// From src/Rendering/0x00565A00_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A00
void GraphicsStructures::ExportValue::InitScalar2(float *source, wchar_t *name)
{
    InitScalar(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    value = *source;
}

// From src/Rendering/0x00565A30_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A30
void GraphicsStructures::ExportValue::Init(void *source)
{
    target = (float *)source;
    row = *(const __m128 *)source;
}

// From src/Rendering/0x00565A70_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A70
void GraphicsStructures::ExportValue::Init(int *source)
{
    intTarget = source;
    irow[0] = source[0];
    irow[1] = source[1];
    irow[2] = source[2];
    irow[3] = source[3];
}

// From src/Rendering/0x00565D60_GraphicsStructures_ExportValue_operator.cpp
// FUNCTION: 0x00565D60
bool GraphicsStructures::ExportValue::operator<(void *other)
{
    wchar_t *pwVar2;
    wchar_t *pwVar3;
    switch (((ExportValue *)other)->valueType)
    {
    case 0:
        pwVar3 = ((Stub *)other)->GetDword_0x20();
        break;
    case 1:
        pwVar3 = ((Stub *)other)->GetDword_0x20_1();
        break;
    case 2:
        pwVar3 = ((Stub *)other)->GetDword_0x20_2();
        break;
    case 3:
        pwVar3 = ((Stub *)other)->GetDword_0x20_3();
        break;
    default:
        pwVar3 = L"";
    }
    switch (valueType)
    {
    case 0:
        pwVar2 = ((Stub *)this)->GetDword_0x20();
        break;
    case 1:
        pwVar2 = ((Stub *)this)->GetDword_0x20_1();
        break;
    case 2:
        pwVar2 = ((Stub *)this)->GetDword_0x20_2();
        break;
    case 3:
        pwVar2 = ((Stub *)this)->GetDword_0x20_3();
        break;
    default:
        pwVar2 = L"";
    }
    return wcscmp(pwVar2, pwVar3) < 0;
}

// From src/Rendering/0x00565E50_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565E50
void GraphicsStructures::ExportValue::Init2(void *source, wchar_t *name)
{
    this->ExportValue::ExportValue(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    row = *(const __m128 *)source;
}

// From src/Rendering/0x00565E90_GraphicsStructures_ExportValue_Init.cpp
// FUNCTION: 0x00565E90
void GraphicsStructures::ExportValue::Init2(float *source, wchar_t *name)
{
    Init(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
}

// From src/Rendering/0x00565ED0_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565ED0
void GraphicsStructures::ExportValue::Init(int *source, wchar_t *name)
{
    this->ExportValue::ExportValue(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    irow[0] = source[0];
    irow[1] = source[1];
    irow[2] = source[2];
    irow[3] = source[3];
}

// From
// src/Rendering/0x00571540_GraphicsStructures_ExportValue_GetValuePointer.cpp
// FUNCTION: 0x00571540
void *GraphicsStructures::ExportValue::GetValuePointer()
{
    switch (valueType)
    {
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

// From src/Rendering/0x005657D0_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x005657D0
void GraphicsStructures::ExportValue::Set(float *source)
{
    target = source;
    value = *source;
}

// From src/Rendering/0x00565A50_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A50
void GraphicsStructures::ExportValue::Init(const float *source)
{
    target = (float *)source;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
}
