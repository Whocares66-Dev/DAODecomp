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
