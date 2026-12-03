// The original translation unit of the object 0x007AC760..0x007AC840 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "DirtyPresetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DirtyPresetMessage::s_classInfo = {-1, 0};

unsigned int DirtyPresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC760_DirtyPresetMessage_Clone.cpp
// FUNCTION: 0x007AC760
void *DirtyPresetMessage::Clone()
{
    DirtyPresetMessage *p = new DirtyPresetMessage(*this);
    return p;
}

// From src/Messaging/0x007AC7D0_DirtyPresetMessage_GetName.cpp
// FUNCTION: 0x007AC7D0
void *DirtyPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"DirtyPresetMessage");
    return &s_name;
}
