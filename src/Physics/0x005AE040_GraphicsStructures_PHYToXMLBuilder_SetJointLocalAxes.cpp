#include <windows.h>
#include <vector>

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[8];
    std::vector<void*> nodes8;
    void* FormatVec3(void* v);
    bool SetAttribute(void* element, void* name, void* value);
    void SetJointLocalAxes(void* a, void* b);
};
}

// FUNCTION: 0x005AE040
void GraphicsStructures::PHYToXMLBuilder::SetJointLocalAxes(void* a, void* b)
{
    static const wchar_t* s_LocalAxis1 = L"LocalAxis1";
    static const wchar_t* s_LocalAxis2 = L"LocalAxis2";
    struct Holder { void* dummy; void** volatile p; };
    Holder h;
    std::vector<void*>::iterator it = nodes8.end();
    h.p = it._Myptr;
    --it;
    SetAttribute(*it, (void*)s_LocalAxis1, FormatVec3(a));
    it = nodes8.end();
    --it;
    SetAttribute(*it, (void*)s_LocalAxis2, FormatVec3(b));
}
