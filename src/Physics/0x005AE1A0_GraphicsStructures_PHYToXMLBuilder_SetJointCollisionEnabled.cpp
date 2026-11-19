#include <windows.h>

void __cdecl _invalid_parameter_noinfo();
int swprintf(wchar_t* buffer, const wchar_t* format, ...);
extern const wchar_t DAT_00ae8078[];
extern const wchar_t DAT_00aecb34[];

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
    void SetJointCollisionEnabled(bool enabled);
};
}

// FUNCTION: 0x005AE1A0
void GraphicsStructures::PHYToXMLBuilder::SetJointCollisionEnabled(bool enabled)
{
    static const wchar_t* s_CollisionEnabled = L"CollisionEnabled";
    wchar_t buf[16];
    swprintf(buf, enabled ? DAT_00ae8078 : DAT_00aecb34);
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
    SetAttribute(*(void**)p, (void*)s_CollisionEnabled, buf);
}
