// Candidate for 0x0072EC00 GUI::GUIOptions::Close. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// These independently verified headers contain overlapping declarations.
// Keep their standalone declarations scoped away from MessageObserver's bases.
namespace ObserverHeader {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
}
namespace MessageReceiverHeader {
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
class CClientOptions {
public:
    void RevertAll();
};

extern CClientOptions* g_ClientOptions;

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};
}

namespace GUI {
class GUIOptions : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIOptions();
    virtual void OnShow();
    virtual void Close();
};
}

// FUNCTION: 0x0072EC00
void GUI::GUIOptions::Close()
{
    g_ClientOptions->RevertAll();
    GUI::GUIScene::Close();
}
