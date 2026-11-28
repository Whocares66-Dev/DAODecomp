#include "GFxFontData.h"

// From src/ThirdParty_Scaleform/0x0095E3A0_FUN_0095E3A0.cpp
// FUNCTION: 0x0095E3A0
GRefCountedObject *GFxFontData::Get(unsigned index, unsigned unused)
{
    if (index < unk28.count)
    {
        GRefCountedObject *result = ((GRefCountedObject **)unk28.data)[index];
        if (result)
            result->AddRef();
        return result;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0095E410_FUN_0095E410.cpp
// FUNCTION: 0x0095E410
float GFxFontData::vfunction11(unsigned index)
{
    if (index == 0xffffffff)
        return 512.0f;
    if (index < glyphArray.count)
    {
        float value = glyphArray.data[index].w / 20.0;
        if (value != 0.0f)
            return value;
    }
    return vfunction9(index);
}

// From src/ThirdParty_Scaleform/0x0095E470_FUN_0095E470.cpp
// FUNCTION: 0x0095E470
float GFxFontData::vfunction12(unsigned index)
{
    if (index != 0xffffffff && glyphArray.count != 0)
    {
        if (index < glyphArray.count)
            return (float)((unsigned short *)glyphArray.data)[index * 6 + 5] / 20.0f;
        return 0.0f;
    }
    return DAT_00B4CC88;
}

// From src/ThirdParty_Scaleform/0x0095E4C0_FUN_0095E4C0.cpp
// FUNCTION: 0x0095E4C0
Rect *GFxFontData::vf30(unsigned index, Rect *out)
{
    if (index == (unsigned)-1)
    {
        out->x1 = out->y1 = 0.0f;
        float v = vfunction11(-1);
        out->x2 = out->x1 + v;
        v = vfunction12(-1);
        out->y2 = out->y1 + v;
        return out;
    }
    if (index < glyphArray.count)
    {
        Glyph *g = &glyphArray.data[index];
        float w = (float)g->w / 20.0;
        if (w == 0.0f)
            w = g->width;
        float h = (float)g->h / 20.0;
        out->x1 = (float)g->x / 20.0;
        out->y1 = (float)g->y / 20.0;
        out->x2 = out->x1 + w;
        out->y2 = out->y1 + h;
        return out;
    }
    out->x1 = out->y1 = 0.0f;
    out->y2 = out->x2 = out->x1 + out->y1;
    Shape *shape;
    if (index < unk28.count && (shape = ((Shape **)unk28.data)[index]) != 0)
    {
        Rect r;
        shape->GetBounds(&r);
        if (r.x2 >= r.x1 && r.y2 >= r.y1)
        {
            out->x1 = r.x1;
            out->y1 = r.y1;
            float w = (double)r.x2 - r.x1;
            out->x2 = out->x1 + w;
            w = (double)r.y2 - r.y1;
            out->y2 = out->y1 + w;
        }
    }
    return out;
}

// From src/ThirdParty_Scaleform/0x00962660_FUN_00962660.cpp
// FUNCTION: 0x00962660
GFxFontData::GFxFontData() throw() : GFxFont(0), unk20(0), unk28(0), glyphArray(0)
{
    *(volatile unsigned *)&unk24 = 0;
    *(volatile unsigned *)&unk28.data = 0;
    *(volatile unsigned *)&unk28.count = 0;
    *(volatile unsigned *)&unk28.capacity = 0;
    *(volatile unsigned *)&table = 0;
    *(volatile unsigned *)&glyphArray.data = 0;
    *(volatile unsigned *)&glyphArray.count = 0;
    *(volatile unsigned *)&glyphArray.capacity = 0;
    *(volatile unsigned *)&fontData.table = 0;
}

// From src/ThirdParty_Scaleform/0x009626C0_vf08.cpp
// FUNCTION: 0x009626C0
void GFxFontData::vf08(void *p)
{
    typedef void(__thiscall * Retain)(void *);
    typedef void(__fastcall * Release)(void *, int);
    if (p)
        (*(Retain **)((char *)p + 8))[0](p);
    if (unk24)
        (*(Release **)((char *)unk24 + 8))[1](unk24, 0);
    unk24 = (Node *)p;
}

// From src/ThirdParty_Scaleform/0x009626F0_vf3C.cpp
// FUNCTION: 0x009626F0
bool GFxFontData::vf3C()
{
    int *p = (int *)table;
    int v;
    if (!p)
        v = (int)p;
    else
        v = *p;
    return v != 0;
}

// From src/ThirdParty_Scaleform/0x00962710_FUN_00962710.cpp
// FUNCTION: 0x00962710
GFxFontData::GFxFontData(const char *name, unsigned flags) throw() : GFxFont(flags), unk20(0), unk24(0), table(0)
{
    fontData.table = 0;
    unk20 = (char *)GMemory::Alloc(strlen(name) + 1);
    if (unk20)
        strcpy_s(unk20, strlen(name) + 1, name);
    unk1C |= 0x2000;
}

// From src/ThirdParty_Scaleform/0x009627C0_FUN_009627C0.cpp
// FUNCTION: 0x009627C0
GFxFontData::~GFxFontData() throw()
{
    unk28.Reset(0);
    if (unk20)
    {
        GMemory::Free(unk20);
        unk20 = 0;
    }
    fontData.Destroy();
    ((GArrayDataBase<int> *)&glyphArray.data)->Clear();
    FUN_0090B3D0(&table);
    unk28.Reset(0);
    if (unk28.data)
        GMemory::Free(unk28.data);
    if (unk24)
        unk24->ops->release(unk24, 0);
}

// From src/ThirdParty_Scaleform/0x00962840_FUN_00962840.cpp
// FUNCTION: 0x00962840
int GFxFontData::vf0C(unsigned short value)
{
    HashIndex *data = &this->data;
    HTable *entries = data->table;
    if (entries != 0)
    {
        int index = data->FUN_00960E10(&value, entries->mask & value);
        if (index >= 0)
        {
            unsigned short *result = &entries->entries[index].key;
            if (result != 0)
            {
                unsigned v = result[1];
                _ReadWriteBarrier();
                return (unsigned short)v;
            }
        }
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x009638E0_FUN_009638E0.cpp
// FUNCTION: 0x009638E0
float GFxFontData::vfunction10(unsigned a, unsigned b)
{
    unsigned short key[2] = {(unsigned short)a, (unsigned short)b};
    int i = fontData.Lookup((const unsigned char *)key);
    if (i >= 0)
    {
        unsigned *entries = *(unsigned **)&fontData;
        float *value = (float *)(entries + (i * 3 + 3));
        if (value != 0)
        {
            *(volatile float *)key = value[1];
            return *(volatile float *)key;
        }
    }
    return 0.0f;
}
