// The original translation unit of the object 0x00716A50..0x00716BD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ShowBookContentsMessage.h"
#include "ECBase/ECString.h"

#include "ShowBookFrontMessage.h"

#include "HideBookFrontMessage.h"

#include "HideBookBackMessage.h"

// From src/Messaging/0x00716A50_ShowBookContentsMessage_Create.cpp
// FUNCTION: 0x00716A50
Messages::Message *ShowBookContentsMessage::Create()
{
    return new ShowBookContentsMessage();
}

// From src/Messaging/0x00716AB0_ShowBookFrontMessage_Create.cpp
// FUNCTION: 0x00716AB0
void *ShowBookFrontMessage::Create()
{
    return new ShowBookFrontMessage();
}

// From src/Messaging/0x00716B10_HideBookFrontMessage_Create.cpp
// FUNCTION: 0x00716B10
void *HideBookFrontMessage::Create()
{
    return new HideBookFrontMessage();
}

// From src/Messaging/0x00716B70_HideBookBackMessage_Create.cpp
// FUNCTION: 0x00716B70
Messages::Message *HideBookBackMessage::Create()
{
    return new HideBookBackMessage();
}
