#include <string>
namespace std
{
template <> wstring::~basic_string();
}
#include <xmmintrin.h>
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)

namespace std
{
template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    void push_back(const T *v);
};
} // namespace std

// The return slot in ECX supplies the storage for the empty string constructor.
std::wstring __fastcall FUN_004c0d90();
struct ReadText
{
    char storage[sizeof(std::wstring)];
    __forceinline ReadText(Gff4::StructReader *reader, unsigned id, const std::wstring &def)
    {
        reader->ReadWStringById(this, id, (void *)&def);
    }
    __forceinline ~ReadText()
    {
        reinterpret_cast<std::wstring *>(this)->~basic_string();
    }
};

namespace GraphicsStructures
{

__declspec(align(16)) struct Matrix4
{
    float a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p;
};

class ObjectNodeLightProbeBlueprint
{
  public:
    char pad0[0x160];
    Matrix4 a;
    Matrix4 b;
    Matrix4 c;
    void LoadIrradianceFile(const std::wstring &path);
};

class GraphicsStructures
{
  public:
    char pad0[0x10];
    std::vector<unsigned int> vec;
    bool ReadLightProbeIrradianceNode(Gff4::StructReader *structReader, ObjectNodeLightProbeBlueprint *blueprint);
};

} // namespace GraphicsStructures

// FUNCTION: 0x0058E6B0
bool GraphicsStructures::GraphicsStructures::ReadLightProbeIrradianceNode(Gff4::StructReader *structReader,
                                                                          ObjectNodeLightProbeBlueprint *blueprint)
{
    unsigned int six = 6;
    struct
    {
        int a, b, c, d;
    } tv;
    Matrix4 m;
    Matrix4 d;
    std::vector<unsigned int> *v = &this->vec;
    v->push_back((const unsigned int *)&six);
    if (structReader->GetTemplateView(&tv)->FindFieldById(0x18c0) != 0)
    {
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c0), &d);
        ((__m128 *)&blueprint->a)[0] = ((__m128 *)&m)[0];
        ((__m128 *)&blueprint->a)[1] = ((__m128 *)&m)[1];
        ((__m128 *)&blueprint->a)[2] = ((__m128 *)&m)[2];
        ((__m128 *)&blueprint->a)[3] = ((__m128 *)&m)[3];
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c1), &d);
        ((__m128 *)&blueprint->b)[0] = ((__m128 *)&m)[0];
        ((__m128 *)&blueprint->b)[1] = ((__m128 *)&m)[1];
        ((__m128 *)&blueprint->b)[2] = ((__m128 *)&m)[2];
        ((__m128 *)&blueprint->b)[3] = ((__m128 *)&m)[3];
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c2), &d);
        ((__m128 *)&blueprint->c)[0] = ((__m128 *)&m)[0];
        ((__m128 *)&blueprint->c)[1] = ((__m128 *)&m)[1];
        ((__m128 *)&blueprint->c)[2] = ((__m128 *)&m)[2];
        ((__m128 *)&blueprint->c)[3] = ((__m128 *)&m)[3];
    }
    else
    {
        ReadText path(structReader, 0x186d, FUN_004c0d90());
        blueprint->LoadIrradianceFile(*reinterpret_cast<std::wstring *>(&path));
    }
    if ((v->first == 0 ? 0 : v->last - v->first) != 0)
    {
        v->last = v->last - 1;
    }
    return true;
}
