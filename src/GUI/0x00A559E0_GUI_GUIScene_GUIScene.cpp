#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Isolate incompatible support declarations in the verified message headers.
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#undef GetClassInfo
#undef RegisterClass
namespace std {
template<> basic_string<unsigned short>::~basic_string();
}






// FUNCTION: 0x00A559E0
GUI::GUIScene::~GUIScene()
{
}


