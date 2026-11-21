#include <windows.h>
#include <xmmintrin.h>

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    void push_back(const T* v);
};
class wstring {
public:
    int unk0;
    wchar_t text[8];
    unsigned size, capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
    void* ReadMatrix4(void* out, void* field, void* defaultValue);
};
}

namespace GraphicsStructures {

__declspec(align(16)) struct Matrix4 {
    float a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p;
};

class ObjectNodeLightProbeBlueprint {
public:
    char pad0[0x160];
    Matrix4 a;
    Matrix4 b;
    Matrix4 c;
    void LoadIrradianceFile(const std::wstring& path);
};

class GraphicsStructures {
public:
    char pad0[0x10];
    std::vector<unsigned int> vec;
    bool ReadLightProbeIrradianceNode(Gff4::StructReader* structReader, ObjectNodeLightProbeBlueprint* blueprint);
};

}

// FUNCTION: 0x0058E6B0
bool GraphicsStructures::GraphicsStructures::ReadLightProbeIrradianceNode(Gff4::StructReader* structReader, ObjectNodeLightProbeBlueprint* blueprint)
{
    unsigned int six = 6;
    struct { int a,b,c,d; } tv;
    Matrix4 m;
    Matrix4 d;
    std::vector<unsigned int>* v = &this->vec;
    v->push_back((const unsigned int*)&six);
    if (structReader->GetTemplateView(&tv)->FindFieldById(0x18c0) != 0) {
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c0), &d);
        ((__m128*)&blueprint->a)[0] = ((__m128*)&m)[0];
        ((__m128*)&blueprint->a)[1] = ((__m128*)&m)[1];
        ((__m128*)&blueprint->a)[2] = ((__m128*)&m)[2];
        ((__m128*)&blueprint->a)[3] = ((__m128*)&m)[3];
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c1), &d);
        ((__m128*)&blueprint->b)[0] = ((__m128*)&m)[0];
        ((__m128*)&blueprint->b)[1] = ((__m128*)&m)[1];
        ((__m128*)&blueprint->b)[2] = ((__m128*)&m)[2];
        ((__m128*)&blueprint->b)[3] = ((__m128*)&m)[3];
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c2), &d);
        ((__m128*)&blueprint->c)[0] = ((__m128*)&m)[0];
        ((__m128*)&blueprint->c)[1] = ((__m128*)&m)[1];
        ((__m128*)&blueprint->c)[2] = ((__m128*)&m)[2];
        ((__m128*)&blueprint->c)[3] = ((__m128*)&m)[3];
    } else {
        std::wstring path = structReader->ReadWStringById(0x186d, std::wstring());
        blueprint->LoadIrradianceFile(path);
    }
    if ((v->first == 0 ? 0 : v->last - v->first) != 0) {
        v->last = v->last - 1;
    }
    return true;
}

