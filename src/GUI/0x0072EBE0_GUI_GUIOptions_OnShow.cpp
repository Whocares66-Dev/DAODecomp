#include "GUI/GUIOptions.h"
#include "CClientOptions.h"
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

extern CClientOptions* g_ClientOptions;



#include "GUI/GUIScene.h"
namespace GUI {

}



// FUNCTION: 0x0072EBE0
void GUI::GUIOptions::OnShow()
{
    g_ClientOptions->CopyToSaved(true);
    GUI::GUIScene::OnShow();
}
