#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    Vector4f* NormalizeW();
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* GetTemplateView(void* out);
    void* ReadFloatVector4(void* out, void* field, void* defaultValue);
};
}

namespace GraphicsStructures {
class GraphicsStructures {
public:
    static bool __stdcall ReadNodeTranslation(void* reader, void* node);
};
}

// FUNCTION: 0x0058CB40
bool __stdcall GraphicsStructures::GraphicsStructures::ReadNodeTranslation(void* reader, void* node)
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
