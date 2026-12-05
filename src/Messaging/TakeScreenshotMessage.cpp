#include "TakeScreenshotMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo TakeScreenshotMessage::s_classInfo = {-1, 0};
unsigned int TakeScreenshotMessage::GetType::s_guard;

// The original destructor omits the derived vftable store.
class __declspec(novtable) TakeScreenshotMessage;

// From src/Messaging/0x00658C50_TakeScreenshotMessage_Clone.cpp
// FUNCTION: 0x00658C50
void *TakeScreenshotMessage::Clone()
{
    return new TakeScreenshotMessage(*this);
}

// From src/Messaging/0x00658EB0_TakeScreenshotMessage_GetName.cpp
// FUNCTION: 0x00658EB0
void *TakeScreenshotMessage::GetName()
{
    static ECBase::ECString s_name(L"TakeScreenshotMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void TakeScreenshotMessage::vf0C()
{
}
