#include <xmmintrin.h>
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

namespace Gff4 {



}

namespace GraphicsStructures {
class GraphicsStructures {
public:
    static bool __stdcall ReadNodeScale(void* reader, void* node);
};
}

__declspec(align(16)) struct ScaleVec4 {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0058CFB0
bool __stdcall GraphicsStructures::GraphicsStructures::ReadNodeScale(void* reader, void* node)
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
