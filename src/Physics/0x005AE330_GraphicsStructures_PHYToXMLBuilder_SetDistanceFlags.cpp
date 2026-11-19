#include <windows.h>

void __cdecl _invalid_parameter_noinfo();
int swprintf(wchar_t* buffer, const wchar_t* format, ...);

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
    void SetDistanceFlags(unsigned flags);
};
}

// FUNCTION: 0x005AE330
void GraphicsStructures::PHYToXMLBuilder::SetDistanceFlags(unsigned flags)
{
    static const wchar_t* s_DistanceFlags = L"DistanceFlags";
    wchar_t buf[256];
    swprintf(buf, L"%u", flags);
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
    SetAttribute(*(void**)p, (void*)s_DistanceFlags, buf);
}
