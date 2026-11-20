namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
    void* ReadVector4ById(void* out, unsigned int fieldId, void* defaultValue);
};
}

struct Vec4f {
    float x, y, z, w;
};

namespace GraphicsStructures {
class GraphicsStructures {
public:
    static bool __stdcall ReadAgeMapElement(void* volatile reader, void* element);
};
}

// FUNCTION: 0x0058D0A0
bool __stdcall GraphicsStructures::GraphicsStructures::ReadAgeMapElement(void* volatile reader, void* element)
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

