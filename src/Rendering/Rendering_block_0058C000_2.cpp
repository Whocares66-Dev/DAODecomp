#include <xmmintrin.h>
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    bool VisitNodeChildren(void* node);
    bool VisitChildNode(void* node);
};
}

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    Vector4f* NormalizeW();
};
}

namespace Gff4 {



}

namespace GraphicsStructures {
bool __stdcall ReadNodeTranslation(void* reader, void* node);
}

namespace Gff4 {



}

namespace GraphicsStructures {
bool __stdcall ReadNodeScale(void* reader, void* node);
}

__declspec(align(16)) struct ScaleVec4 {
    float x;
    float y;
    float z;
    float w;
};

namespace Gff4 {



}

struct Vec4f {
    float x, y, z, w;
};

namespace GraphicsStructures {
bool __stdcall ReadAgeMapElement(void* volatile reader, void* element);
}

namespace Gff4 {


}

class ObjectNode;

namespace Multithreading {
}

struct Vec4F {
    float x, y, z, w;
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

namespace GraphicsStructures {
bool __stdcall ReadNodeBoundingBox(Gff4::StructReader* reader, Multithreading::SynchSafePointer<ObjectNode> nodePtr);
}

// From src/Rendering/0x0058C1C0_GraphicsStructures_ModelHierarchyReader_VisitChildNode.cpp
// FUNCTION: 0x0058C1C0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNode(void* node)
{
    VisitNodeChildren(node);
    return true;
}

// From src/Rendering/0x0058CB40_GraphicsStructures_ReadNodeTranslation.cpp
// FUNCTION: 0x0058CB40
bool __stdcall GraphicsStructures::ReadNodeTranslation(void* reader, void* node)
{
    Math::Vector4f buf;
    Math::Vector4f out;
    Math::Vector4f def;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    Gff4::StructReader* r = (Gff4::StructReader*)reader;
    r->ReadFloatVector4(&out, ((Gff4::TemplateView*)r->GetTemplateView(&buf))->FindFieldById(0x179f), &def);
    def.x = out.x;
    def.y = out.y;
    def.z = out.z;
    def.w = out.w;
    def.NormalizeW();
    *(__m128*)((char*)node + 0x20) = *(__m128*)&def;
    return true;
}

// From src/Rendering/0x0058CFB0_GraphicsStructures_ReadNodeScale.cpp
// FUNCTION: 0x0058CFB0
bool __stdcall GraphicsStructures::ReadNodeScale(void* reader, void* node)
{
    Gff4::StructReader* r = (Gff4::StructReader*)reader;
    float def = 1.0f;
    ScaleVec4 s;
    void* field = ((Gff4::TemplateView*)r->GetTemplateView(&s.x))->FindFieldById(0x1886);
    float f = r->ReadFloat(field, &def);
    s.x = f;
    s.y = f;
    s.z = f;
    *(__m128*)((char*)node + 0x30) = *(__m128*)&s;
    return true;
}

// From src/Rendering/0x0058D0A0_GraphicsStructures_ReadAgeMapElement.cpp
// FUNCTION: 0x0058D0A0
bool __stdcall GraphicsStructures::ReadAgeMapElement(void* volatile reader, void* element)
{
    Gff4::StructReader* self = (Gff4::StructReader*)reader;
    float def0 = 0.0f;
    Vec4f vec;
    Vec4f buf;
    float* e = (float*)element;
    void* f1 = ((Gff4::TemplateView*)self->GetTemplateView(&vec.x))->FindFieldById(0x1798);
    e[0] = self->ReadFloat(f1, &def0);
    *(float*)&reader = 0.0f;
    void* f2 = ((Gff4::TemplateView*)self->GetTemplateView(&vec.x))->FindFieldById(0x1799);
    e[6] = self->ReadFloat(f2, (float*)&reader);
    *(float*)&reader = 0.0f;
    void* f3 = ((Gff4::TemplateView*)self->GetTemplateView(&vec.x))->FindFieldById(0x179a);
    e[7] = self->ReadFloat(f3, (float*)&reader);
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    vec.w = 0.0f;
    Vec4f* p = (Vec4f*)self->ReadVector4ById(&buf, 0x179b, &vec);
    *(Vec4f*)((char*)element + 8) = *p;
    return true;
}

// From src/Rendering/0x0058D2F0_GraphicsStructures_ReadNodeBoundingBox.cpp
// FUNCTION: 0x0058D2F0
bool __stdcall GraphicsStructures::ReadNodeBoundingBox(Gff4::StructReader* reader, Multithreading::SynchSafePointer<ObjectNode> nodePtr)
{
    Gff4::StructReader* sr = reader;
    Vec4F view;
    Vec4F def;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    Vec4 val;
    sr->ReadFloatVector4(&val, ((Gff4::TemplateView*)sr->GetTemplateView(&view))->FindFieldById(0x17a6), &def);
    ObjectNode* node = nodePtr.Get();
    if ((void*)((char*)node + 0xe0) != (void*)&val) {
        unsigned* __restrict d = (unsigned*)((char*)node + 0xe0);
        unsigned* s = (unsigned*)&val;
        unsigned a = s[0];
        unsigned b = s[1];
        d[0] = a;
        unsigned c = s[2];
        d[1] = b;
        unsigned e = s[3];
        d[2] = c;
        d[3] = e;
    }
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    sr->ReadFloatVector4(&val, ((Gff4::TemplateView*)sr->GetTemplateView(&view))->FindFieldById(0x17a7), &def);
    if ((void*)((char*)node + 0xf0) != (void*)&val) {
        unsigned* __restrict d = (unsigned*)((char*)node + 0xf0);
        unsigned* s = (unsigned*)&val;
        unsigned a = s[0];
        unsigned b = s[1];
        d[0] = a;
        unsigned c = s[2];
        d[1] = b;
        unsigned e = s[3];
        d[2] = c;
        d[3] = e;
    }
    return true;
}
