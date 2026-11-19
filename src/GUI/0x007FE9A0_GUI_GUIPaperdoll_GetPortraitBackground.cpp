namespace Stub {
struct Settings {
    float GetFloat_0xC();  // 0x00478290
};
}

struct Pad1 { int pad[0x598 / 4]; };
struct Pad2 { int pad[0x6c / 4]; };

namespace SmartData {
struct Holder2 : Pad2, Stub::Settings {};
struct Attribute;
struct Holder1 : Pad1 {
    struct A2 { Holder2& Get(); } inner;
};
struct Attribute {
    Holder1& Get();  // 0x0053CC40
};
}

namespace GUI {
}
#define DAOH_HAS_SmartData_Attribute
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FE9A0
float GUI::GUIPaperdoll::GetPortraitBackground()
{
    return attr.Get().inner.Get().GetFloat_0xC();
}
