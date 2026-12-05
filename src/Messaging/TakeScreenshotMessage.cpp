#include "TakeScreenshotMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo TakeScreenshotMessage::s_classInfo = {-1, 0};
unsigned int TakeScreenshotMessage::GetType::s_guard;

// The original destructor omits the derived vftable store.
class __declspec(novtable) TakeScreenshotMessage;

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TakeScreenshotMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void TakeScreenshotMessage::vf0C()
{
}
