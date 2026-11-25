#include <vector>
#include "GUI/DragonAgeGUISystem.h"


#include <LocString.h>

class PopupSubObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int arg);
};

namespace GUI {
class GUIPopupLayer {
public:
    void SetPopupData(void* popupData);
    int pad0[0x4c];
    PopupSubObject sub130;
};
}



// FUNCTION: 0x00606BD0
bool GUI::DragonAgeGUISystem::ShowPopup(void* popupData)
{
    bool result = false;
    if (!popupPending && !dialogBoxUp) {
        LocString* s = (LocString*)((char*)popupData + 0x28);
        if (s->EnsureResolved()) {
            result = true;
            popupPending = true;
            GUIPopupLayer* layer = (GUI::GUIPopupLayer *)(Scene(0x1e));
            if (layer != 0) {
                layer->SetPopupData(popupData);
                layer->sub130.vf54(1);
            }
        }
    }
    return result;
}
