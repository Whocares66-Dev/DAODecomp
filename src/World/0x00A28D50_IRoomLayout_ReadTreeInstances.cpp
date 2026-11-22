#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#define ListReader StructListReader
#include "Gff4/StructReader.h"
#undef ListReader
#define StructReader ListElementReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader

struct Color4f {
    float x, y, z, w;
    Color4f(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
};
struct __declspec(align(16)) Vector3f {
    float x, y, z;
    __forceinline const float* Data() const { return &x; }
    Vector3f(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct TreeInstance {
    unsigned int id;
    unsigned int pad4[3];
    __declspec(align(16)) Math::Vector4f position;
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

unsigned int Gff4::StructReader::ReadDword(unsigned int* field, unsigned int* value)
{
    if (field != 0) {
        unsigned int buf[2];
        StructReader* s = this;
        unsigned int* q = s->GetQword_0x0(buf);
        int b = *(int*)(*(int*)q + 0x18) + *(int*)q;
        return Gff4::ReadDwordAt((void*)b, ((unsigned int*)field)[2] + (unsigned int)dataPtr - b);
    }
    return *value;
}

float Gff4::StructReader::ReadFloat(void* field, float* defaultValue)
{
    if (field != 0) {
        unsigned int local[2];
        int obj = *(int*)GetQword_0x0(local);
        int base = *(int*)(obj + 0x18) + obj;
        int off = (int)dataPtr + *(int*)((char*)field + 8) - base;
        return Gff4::ReadFloat((void*)base, off);
    }
    return *defaultValue;
}

unsigned char Gff4::StructReader::ReadByte(void* field, unsigned char* defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        StructReader* s = this;
        unsigned int* q = s->GetQword_0x0(buf);
        int b = *(int*)(*(int*)q + 0x18) + *(int*)q;
        return Gff4::ReadByte((void*)b, ((int*)field)[2] + (int)dataPtr - b);
    }
    return *defaultValue;
}

void* Gff4::StructReader::ReadFloatVector4(void* out, void* field, float* defaultValue)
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
    o[0] = defaultValue[0];
    o[1] = defaultValue[1];
    o[2] = defaultValue[2];
    o[3] = defaultValue[3];
    return out;
}

void* Gff4::StructReader::ReadFloatVector4(void* out, void* field, void* defaultData)
{
    const Quaternion& rotation = *static_cast<const Quaternion*>(defaultData);
    if (field != 0) {
        unsigned int buf[2];
        unsigned int* p = GetQword_0x0(buf);
        char* base = *(char**)p;
        void* data = base + *(int*)(base + 0x18);
        int offset = *(int*)((char*)field + 8) + (int)dataPtr - (int)data;
        ReadFloatVector4At(out, data, offset);
        return out;
    }
    ((float*)out)[0] = rotation.x;
    ((float*)out)[1] = rotation.y;
    ((float*)out)[2] = rotation.z;
    ((float*)out)[3] = rotation.w;
    return out;
}

void* Gff4::StructReader::ReadFloatVector4ById(void* out, unsigned int id, float* defaultValue)
{
    struct B { int a, b, c, d; } buf;
    ReadFloatVector4(out, GetTemplateView(&buf)->FindFieldById(id), (void*)defaultValue);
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
    if (list.base != 0 && (n = *(unsigned int*)list.base) != 0 && treeInstances.count == 0) {
        TreeInstanceArray* arr = &treeInstances;
        arr->Resize(n);
        for (i = 0; i < n;) {
        unsigned int idDefault = 0;
        unsigned char flagDefault = 0;
        Quaternion rotationDefault(0, 0, 0, 1);
        float scaleDefault = 0.0f;
        Color4f tintDefault(1, 1, 1, 1);
        do {
            unsigned int idTemplate[4];
            unsigned int positionTemplate[4];
            unsigned int scaleTemplate[4];
            unsigned int tintTemplate[4];
            unsigned int flagsTemplate[4];
            Gff4::ListElementReader element = list.GetStructElement(i);
            Gff4::StructReader& elem = reinterpret_cast<Gff4::StructReader&>(element);
            TreeInstance* p;
            if (i >= arr->count) {
                p = &TreeInstanceArray::s_default;
            } else {
                p = &arr->data[i];
            }
            field = elem.GetTemplateView(idTemplate)->FindFieldById(0xd1d);
            p->id = elem.ReadDword((unsigned int*)field, &idDefault);
            elem.ReadFloatVector3(positionResult, elem.GetTemplateView(positionTemplate)->FindFieldById(4), Vector3f(0, 0, 0).Data());
            *(__m128*)&p->position = *(__m128*)positionResult;

            float* r = (float*)elem.ReadFloatVector4ById(rotationResult, 5, &rotationDefault.x);
            p->rotation[0] = r[0];
            p->rotation[1] = r[1];
            p->rotation[2] = r[2];
            p->rotation[3] = r[3];

            field = elem.GetTemplateView(scaleTemplate)->FindFieldById(0xd1c);
            p->scale = elem.ReadFloat(field, &scaleDefault);

            elem.ReadFloatVector4(tintResult, elem.GetTemplateView(tintTemplate)->FindFieldById(0xd2f), &tintDefault.x);
            Color4f color(tintResult[0], tintResult[1], tintResult[2], 0);
            unsigned int first = *(const volatile unsigned int*)&color.x;
            color.w = tintResult[3];
            unsigned int second = *(const volatile unsigned int*)&color.y;
            unsigned int third = *(const volatile unsigned int*)&color.z;
            unsigned int fourth = *(const unsigned int*)&color.w;
            volatile unsigned int* dst = (unsigned int*)&p->tint;
            dst[0] = first; dst[1] = second; dst[2] = third; dst[3] = fourth;

            field = elem.GetTemplateView(flagsTemplate)->FindFieldById(0xd33);
            p->flags = elem.ReadByte(field, &flagDefault);
        } while (++i < n);
        }
    }
}
