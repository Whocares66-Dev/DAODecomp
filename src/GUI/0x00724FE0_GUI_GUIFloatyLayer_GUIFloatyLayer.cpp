#include "GUI/GUIScene.h"
#include "GUI/GUIFloatyLayer.h"
#include "SmartData/Attribute.h"
#include <vector>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"






// FUNCTION: 0x00724FE0
GUI::GUIFloatyLayer::GUIFloatyLayer()
    : GUIScene(L"FloatyLayer", L"FloatyLayer", 0, 0, 0x0)
{
}
