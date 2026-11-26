#include "GUI/GUICharacterRecord.h"
#include "GUI/GUIScene.h"

namespace GUI {


class PendingObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(int flags);
};


}

// From src/GUI/0x0073C3B0_GUI_GUICharacterRecord_Clone.cpp
// FUNCTION: 0x0073C3B0
SmartData::SmartObject* GUI::GUICharacterRecord::Clone()
{
    return new GUICharacterRecord(this);
}

// From src/GUI/0x0073BF30_GUI_GUICharacterRecord_Close.cpp
// FUNCTION: 0x0073BF30
void GUI::GUICharacterRecord::Close()
{
    PendingObject* p = (GUI::PendingObject *)(paperdoll);
    if (p != 0) {
        p->Release(1);
        paperdoll = 0;
    }
    GUIScene::Close();
}
