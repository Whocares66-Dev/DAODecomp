void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
struct NodeVec {
    unsigned f0;
    unsigned f4;
    unsigned f8;
};
class PHYToXMLBuilder {
public:
    char pad0[8];
    NodeVec nodes8;
    bool SetAttribute(void* element, void* name, void* value);
    void SetShapeAllowEmitterSpawn(bool allow);
};
}

// FUNCTION: 0x005AD220
void GraphicsStructures::PHYToXMLBuilder::SetShapeAllowEmitterSpawn(bool allow)
{
    static const wchar_t* s_AllowEmitterSpawn = L"AllowEmitterSpawn";
    const wchar_t* value = allow ? L"true" : L"false";
    GraphicsStructures::NodeVec* p = &nodes8;
    unsigned last = p->f8;
    if (p->f4 > last) {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec* v = p;
    struct { unsigned a; unsigned b; } volatile tmp;
    tmp.b = last;
    if (last <= p->f4) {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec*)(last - 4);
    if (!((unsigned)p < v->f8)) {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void**)p, (void*)s_AllowEmitterSpawn, (void*)value);
}
