#include "SmartData/Attribute.h"
namespace GUI {
class GUIScene {
public:
    void OnShow();
    int pad0[0x2F];   // 0x00..0xBB
    bool shown;       // 0xBC
};

class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback(const GUIBookback& other);
    virtual ~GUIBookback();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    int pad0C4[7];    // rest of object, up to 0xE0 total
};
}

// FUNCTION: 0x007174A0
void* GUI::GUIBookback::Clone()
{
    return new GUIBookback(*this);
}
