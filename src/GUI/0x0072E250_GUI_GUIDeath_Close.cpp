// Candidate for 0x0072E250 GUI::GUIDeath::Close.

#include <LocString.h>


class Helper {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21(const LocString& s);
};

namespace GUI {

class GUIScene {
public:
    void Close();
};

class GUIDeath : public GUIScene {
public:
    char pad0[0xc0];
    Helper GUIDeath_data;
    void Close();
};

}

// FUNCTION: 0x0072E250
void GUI::GUIDeath::Close()
{
    GUIScene::Close();
    GUIDeath_data.Slot21(LocString());
}
