#include "ConversationLine.h"

// FUNCTION: 0x006ED1C0
ConversationLine::ConversationLine(unsigned int line_strref)
    : SmartData::SmartObject(), attr58(0u), attr68(line_strref), attr78(*(bool*)&line_strref = true)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}
