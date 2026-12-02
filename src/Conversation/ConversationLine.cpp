#include "ConversationLine.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"

// From src/Conversation/0x006EB600_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006EB600
ConversationLine::~ConversationLine()
{
}

// From src/Conversation/0x006ECFE0_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006ECFE0
ConversationLine::ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
    : attr58(speaker_name_strref), attr68(line_strref), attr78(*(bool *)&speaker_name_strref = false)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}

// From src/Conversation/0x006ED1C0_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006ED1C0
ConversationLine::ConversationLine(unsigned int line_strref)
    : SmartData::SmartObject(), attr58(0u), attr68(line_strref), attr78(*(bool *)&line_strref = true)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}
