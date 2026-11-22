#include <xmmintrin.h>
#include "Gff4/TemplateView.h"

namespace Math {
struct __declspec(align(16)) Vector4f { float x, y, z, w; };
}

struct Color4f {
    float x, y, z, w;
    Color4f(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
};
struct Quaternion {
    float x, y, z, w;
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
};
struct __declspec(align(16)) Vector3f {
    float x, y, z;
    Vector3f(float a, float b, float c) : x(a), y(b), z(c) {}
};
namespace Gff4 {
void* ReadFloatVector4At(void*, void*, int);
unsigned int ReadDwordAt(void*, unsigned int);
float ReadFloat(void*, int);
unsigned char ReadByte(void*, int);
void* CopyFloatVector4At(void*, void*, int);
struct StructReader {
    int pad0[3];
    char* dataPtr;
    unsigned int* GetQword_0x0(unsigned int* out);
    TemplateView* GetTemplateView(void* out);
    void* ReadList(void* out, void* field);
    unsigned int ReadDword(void* field, const unsigned int& defaultValue);
    float ReadFloat(void* field, const float& defaultValue);
    unsigned char ReadByte(void* field, const unsigned char& defaultValue);
    void* ReadFloatVector3(void* out, void* field, const Vector3f& defaultValue);
    void* ReadFloatVector4(void* out, void* field, const Color4f& defaultValue);
    void* ReadFloatVector4(void* out, void* field, const Quaternion& defaultValue);
    void* ReadFloatVector4ById(void* out, unsigned int id, const Quaternion& defaultValue);
};
struct ListReader {
    void* dataPtr;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkC;
    StructReader GetStructElement(unsigned int index);
};
}

struct TreeInstance {
    unsigned int id;
    unsigned int pad4[3];
    Math::Vector4f position;
    float rotation[4];
    float scale;
    Color4f tint;
    unsigned char flags;
};

class TreeInstanceArray {
public:
    TreeInstance* data;
    unsigned int count;
    void Resize(unsigned int n);
    static TreeInstance s_default;
};

class IRoomLayout {
public:
    int pad0[0x10C / 4];
    TreeInstanceArray treeInstances;
    void ReadTreeInstances(Gff4::StructReader* reader);
};

unsigned int Gff4::StructReader::ReadDword(void* field, const unsigned int& value)
{
    if (field != 0) {
        unsigned int buf[2];
        StructReader* s = this;
        unsigned int* q = s->GetQword_0x0(buf);
        int b = *(int*)(*(int*)q + 0x18) + *(int*)q;
        return Gff4::ReadDwordAt((void*)b, ((unsigned int*)field)[2] + (unsigned int)dataPtr - b);
    }
    return value;
}

float Gff4::StructReader::ReadFloat(void* field, const float& defaultValue)
{
    if (field != 0) {
        unsigned int local[2];
        int obj = *(int*)GetQword_0x0(local);
        int base = *(int*)(obj + 0x18) + obj;
        int off = (int)dataPtr + *(int*)((char*)field + 8) - base;
        return Gff4::ReadFloat((void*)base, off);
    }
    return defaultValue;
}

unsigned char Gff4::StructReader::ReadByte(void* field, const unsigned char& defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        StructReader* s = this;
        unsigned int* q = s->GetQword_0x0(buf);
        int b = *(int*)(*(int*)q + 0x18) + *(int*)q;
        return Gff4::ReadByte((void*)b, ((int*)field)[2] + (int)dataPtr - b);
    }
    return defaultValue;
}

void* Gff4::StructReader::ReadFloatVector4(void* out, void* field, const Color4f& defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        unsigned int* p = GetQword_0x0(buf);
        char* base = (char*)*p;
        char* data = base + *(int*)(base + 0x18);
        int offset = *(int*)((char*)field + 8) + (int)dataPtr - (int)data;
        CopyFloatVector4At(out, data, offset);
        return out;
    }
    float* o = (float*)out;
    o[0] = defaultValue.x;
    o[1] = defaultValue.y;
    o[2] = defaultValue.z;
    o[3] = defaultValue.w;
    return out;
}

void* Gff4::StructReader::ReadFloatVector4(void* out, void* field, const Quaternion& defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        unsigned int* p = GetQword_0x0(buf);
        char* base = *(char**)p;
        void* data = base + *(int*)(base + 0x18);
        int offset = *(int*)((char*)field + 8) + (int)dataPtr - (int)data;
        ReadFloatVector4At(out, data, offset);
        return out;
    }
    ((float*)out)[0] = defaultValue.x;
    ((float*)out)[1] = defaultValue.y;
    ((float*)out)[2] = defaultValue.z;
    ((float*)out)[3] = defaultValue.w;
    return out;
}

void* Gff4::StructReader::ReadFloatVector4ById(void* out, unsigned int id, const Quaternion& defaultValue)
{
    struct B { int a, b, c, d; } buf;
    ReadFloatVector4(out, GetTemplateView(&buf)->FindFieldById(id), defaultValue);
    return out;
}

// FUNCTION: 0x00A28D50
void IRoomLayout::ReadTreeInstances(Gff4::StructReader* reader)
{
    Gff4::ListReader list;
    union { unsigned int listTemplate[4]; __declspec(align(16)) float positionResult[4]; };
    float rotationResult[4];
    float tintResult[4];
    unsigned int n;
    unsigned int i = 0;

    void* field = reader->GetTemplateView(listTemplate)->FindFieldById(0xd1a);
    reader->ReadList(&list, field);
    n = 0;
    if (list.dataPtr != 0 && (n = *(unsigned int*)list.dataPtr) != 0 && treeInstances.count == 0) {
        TreeInstanceArray* arr = &treeInstances;
        arr->Resize(n);
        for (i = 0; i < n; i++) {
            unsigned int idTemplate[4];
            unsigned int positionTemplate[4];
            unsigned int scaleTemplate[4];
            unsigned int tintTemplate[4];
            unsigned int flagsTemplate[4];
            Gff4::StructReader elem = list.GetStructElement(i);
            TreeInstance* p;
            if (i >= arr->count) {
                p = &TreeInstanceArray::s_default;
            } else {
                p = &arr->data[i];
            }
            field = elem.GetTemplateView(idTemplate)->FindFieldById(0xd1d);
            p->id = elem.ReadDword(field, 0u);
            const unsigned char flagDefault = 0;
            elem.ReadFloatVector3(positionResult, elem.GetTemplateView(positionTemplate)->FindFieldById(4), Vector3f(0, 0, 0));
            *(__m128*)&p->position = *(__m128*)positionResult;

            float* r = (float*)elem.ReadFloatVector4ById(rotationResult, 5, Quaternion(0, 0, 0, 1));
            p->rotation[0] = r[0];
            p->rotation[1] = r[1];
            p->rotation[2] = r[2];
            p->rotation[3] = r[3];

            field = elem.GetTemplateView(scaleTemplate)->FindFieldById(0xd1c);
            p->scale = elem.ReadFloat(field, 0.0f);

            elem.ReadFloatVector4(tintResult, elem.GetTemplateView(tintTemplate)->FindFieldById(0xd2f), Color4f(1, 1, 1, 1));
            Color4f color(tintResult[0], tintResult[1], tintResult[2], 0);
            unsigned int first = *(const volatile unsigned int*)&color.x;
            color.w = tintResult[3];
            unsigned int second = *(const volatile unsigned int*)&color.y;
            unsigned int third = *(const volatile unsigned int*)&color.z;
            unsigned int fourth = *(const unsigned int*)&color.w;
            volatile unsigned int* dst = (unsigned int*)&p->tint;
            dst[0] = first; dst[1] = second; dst[2] = third; dst[3] = fourth;

            field = elem.GetTemplateView(flagsTemplate)->FindFieldById(0xd33);
            p->flags = elem.ReadByte(field, flagDefault);
        }
    }
}
