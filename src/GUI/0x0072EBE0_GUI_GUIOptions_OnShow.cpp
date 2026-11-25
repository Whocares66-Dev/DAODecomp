#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
// Candidate for 0x0072EBE0 GUI::GUIOptions::OnShow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)

#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
class CClientOptions {
public:
    void CopyToSaved(bool);
};

extern CClientOptions* g_ClientOptions;



#include "GUI/GUIScene.h"
namespace GUI {

}

namespace GUI {
class GUIOptions : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~GUIOptions();
    virtual void OnShow();
    virtual void Close();
};
}

// FUNCTION: 0x0072EBE0
void GUI::GUIOptions::OnShow()
{
    g_ClientOptions->CopyToSaved(true);
    GUI::GUIScene::OnShow();
}
