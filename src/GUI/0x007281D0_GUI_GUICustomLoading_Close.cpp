#include "ECBase/ECString.h"
// Candidate for 0x007281D0 GUI::GUICustomLoading::Close.



namespace GUI {
class Loader {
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
    virtual void GetText(const ECBase::ECString& out);
};

class GUIScene {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Close();
    int pad4[47];
};

class GUICustomLoading : public GUIScene {
public:
    Loader loader0C0;
    void Close();
};
}

// FUNCTION: 0x007281D0
void GUI::GUICustomLoading::Close()
{
    GUIScene::Close();
    loader0C0.GetText(L"");
}
