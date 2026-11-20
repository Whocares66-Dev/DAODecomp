#include <windows.h>
#include <vector>

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[4];
    void* obj4;
    std::vector<void*> nodes8;
    bool SetAttribute(void* element, void* name, void* value);
    void SetCollisionObjectType(int type);
};
}

// FUNCTION: 0x005AD000
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectType(int type)
{
    static wchar_t* s_Static = L"Static";
    static wchar_t* s_Dynamic = L"Dynamic";
    static wchar_t* s_Kinematic = L"Kinematic";
    switch (type) {
    case 0:
        SetAttribute(*nodes8.rbegin(), s_Dynamic, L"true");
        break;
    case 1:
        SetAttribute(*nodes8.rbegin(), s_Kinematic, L"true");
        break;
    case 2:
        SetAttribute(*nodes8.rbegin(), s_Static, L"true");
        break;
    }
}
