#include "ConversationLine.h"

// FUNCTION: 0x006ECFE0
ConversationLine::ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
    : attr58(speaker_name_strref), attr68(line_strref), attr78(*(bool*)&speaker_name_strref = false)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}
