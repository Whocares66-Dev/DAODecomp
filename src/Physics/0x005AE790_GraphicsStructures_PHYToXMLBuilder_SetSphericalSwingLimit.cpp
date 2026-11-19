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
    void* FormatVec3(void* v);
    bool SetAttribute(void* element, void* name, void* value);
    void SetSphericalSwingLimit(void* param);
};
}

// FUNCTION: 0x005AE790
void GraphicsStructures::PHYToXMLBuilder::SetSphericalSwingLimit(void* param)
{
    static const wchar_t* s_SwingLimit = L"SwingLimit";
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
    void* value = FormatVec3(param);
    SetAttribute(*(void**)p, (void*)s_SwingLimit, value);
}
