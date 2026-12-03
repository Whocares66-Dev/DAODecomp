// The original translation unit of the object 0x0077EC00..0x0077ECE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ShowFloatyMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowFloatyMessage::s_classInfo = {-1, 0};

unsigned int ShowFloatyMessage::GetType::s_guard;

// From src/Messaging/0x0077EC00_ShowFloatyMessage_Clone.cpp
// FUNCTION: 0x0077EC00
void *ShowFloatyMessage::Clone()
{
    ShowFloatyMessage *p = new ShowFloatyMessage(*this);
    return p;
}

// From src/Messaging/0x0077EC70_ShowFloatyMessage_GetName.cpp
// FUNCTION: 0x0077EC70
void *ShowFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowFloatyMessage");
    return &s_name;
}
