#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

extern Eclipse::IGraphicsInternal* g_graphics;

namespace GUI {

class GUISystem {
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
    virtual void Slot13(int arg);
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void OpenScreen(void* name);
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25(int arg);
};

class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, ECBase::ECString* column);
};

}



class CClientExoApp {
public:
    char pad0[0x158];
    GUI::GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;
extern int __security_cookie;

namespace GUI {

}

// The sound's name is the caller's temporary.
static __forceinline void PlayGUISound(int row, const ECBase::ECString& column)
{
    GUI::GUIManager::Get()->PlayGUISound(row, (ECBase::ECString*)&column);
}

// Isolate incompatible support declarations in the verified message headers.
#undef GetClassInfo
#undef RegisterClass
namespace std {
template<> basic_string<unsigned short>::~basic_string();
}

// From src/GUI/0x00A55820_GUI_GUIScene_OnShow.cpp
// FUNCTION: 0x00A55820
void GUI::GUIScene::OnShow()
{
    if (!name.empty()) {
        if ((behaviourMask & 1) != 0) {
            // The verified layout exposes the vtable pointer in unk0.
                        g_graphics->SetWorldVisible(false);
        }
        system->OpenScreen(&name);
        if ((behaviourMask & 2) != 0) {
            PlayGUISound(2, L"Click");
        }
        shown = true;
        hiddenKept = false;
        if ((behaviourMask & 8) != 0) {
            g_clientExoApp->guiSystem->Slot25(1);
            g_clientExoApp->guiSystem->Slot13(0x3b);
        }
    }
}

// From src/GUI/0x00A559E0_GUI_GUIScene_GUIScene.cpp
// FUNCTION: 0x00A559E0
GUI::GUIScene::~GUIScene()
{
}
