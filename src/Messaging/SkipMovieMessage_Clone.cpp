// The original translation unit of the object 0x0077F060..0x0077F140 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SkipMovieMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SkipMovieMessage::s_classInfo = {-1, 0};

unsigned int SkipMovieMessage::GetType::s_guard;

// From src/Messaging/0x0077F060_SkipMovieMessage_Clone.cpp
// FUNCTION: 0x0077F060
void *SkipMovieMessage::Clone()
{
    return new SkipMovieMessage(*this);
}

// From src/Messaging/0x0077F0D0_SkipMovieMessage_GetName.cpp
// FUNCTION: 0x0077F0D0
void *SkipMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipMovieMessage");
    return &s_name;
}
