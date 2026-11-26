#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "EclipseGame.h"
#include <vector>
#include <windows.h>

namespace SmartData {
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
};
class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    int Get();
};
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    int pad[4];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
}

class OfferManager {
public:
    void RequestWalletBalance();
};

struct OnlineFeatures {
    char pad0[0x6d1c];
    OfferManager* offerMgr;
    char* p6d20;
};



namespace GUI {
class GUIPurchaseConfirm : public GUI::GUIScene {
public:
    GUIPurchaseConfirm(const GUIPurchaseConfirm& other) : GUIScene(other) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPurchaseConfirm();
    virtual void OnShow();
    int pad[(0xc0 - sizeof(GUIScene)) / 4];
};
}

namespace GUI {
class Ingredient {
public:
    char pad0[0x100];
    Ingredient(void* a, void* b);
};

class IngredientList {
public:
    std::vector<void*>* GetAddress_0xC();
};

class Recipe {
public:
    char pad0[0xb0];
    IngredientList list;
    void AddIngredient(void* a, void* b);
};
}

namespace GUI {
class GUICrafting {
public:
    GUICrafting(const GUICrafting& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICrafting();
    virtual void OnShow();
    virtual void Close();

    char pad0[0xec - 0x04];
};
}

// From src/GUI/0x007249D0_GUI_GUIPurchaseConfirm_OnShow.cpp
// FUNCTION: 0x007249D0
void GUI::GUIPurchaseConfirm::OnShow()
{
    if (EclipseGame::Get()) {
        if (EclipseGame::Get()->GetOnlineFeatures()->offerMgr) {
            if (EclipseGame::Get()->GetOnlineFeatures()->p6d20) {
                if (((SmartData::Attribute*)(EclipseGame::Get()->GetOnlineFeatures()->p6d20 + 0x18c))->Get() != -3) {
                    EclipseGame::Get()->GetOnlineFeatures()->offerMgr->RequestWalletBalance();
                }
            }
        }
    }
    GUIScene::OnShow();
}

// From src/GUI/0x007273C0_GUI_Recipe_AddIngredient.cpp
// FUNCTION: 0x007273C0
void GUI::Recipe::AddIngredient(void* a, void* b)
{
    b = new GUI::Ingredient(a, b);
    this->list.GetAddress_0xC()->push_back(b);
}

// From src/GUI/0x00727C10_GUI_GUICrafting_Clone.cpp
// FUNCTION: 0x00727C10
void* GUI::GUICrafting::Clone()
{
    return new GUICrafting(*this);
}
