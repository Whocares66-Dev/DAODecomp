#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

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
    virtual void* Clone();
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
    virtual void* Clone();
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

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUIPurchaseConfirm : public GUI::GUIScene {
public:
    GUIPurchaseConfirm(const GUIPurchaseConfirm& other) : GUIScene(other) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPurchaseConfirm();
    virtual void OnShow();
    int pad[(0xc0 - sizeof(GUIScene)) / 4];
};
}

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
