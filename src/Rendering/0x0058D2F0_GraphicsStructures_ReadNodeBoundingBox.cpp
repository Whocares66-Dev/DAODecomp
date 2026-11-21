namespace Gff4 {
struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};
struct StructReader {
    void* GetTemplateView(void* out);
    void* ReadFloatVector4(void* out, void* field, void* defaultValue);
};
}

class ObjectNode;

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    ~SynchSafePointer() { Release(); }
    void Release();
    T* Get();
private:
    T* target;
    unsigned char weak;
};
}

struct Vec4F {
    float x, y, z, w;
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

namespace GraphicsStructures {
class GraphicsStructures {
public:
    static bool __stdcall ReadNodeBoundingBox(Gff4::StructReader* reader, Multithreading::SynchSafePointer<ObjectNode> nodePtr);
};
}

// FUNCTION: 0x0058D2F0
bool __stdcall GraphicsStructures::GraphicsStructures::ReadNodeBoundingBox(Gff4::StructReader* reader, Multithreading::SynchSafePointer<ObjectNode> nodePtr)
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
