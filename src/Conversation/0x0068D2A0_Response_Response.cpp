#include "Response.h"

// FUNCTION: 0x0068D2A0
Response::Response(const void* text_ecstring, int icon)
    : attrStr(*(const ECBase::ECString*)text_ecstring), attrInt(icon)
{
    AddNamedMember(L"Text", &attrStr);
    AddNamedMember(L"Icon", &attrInt);
}
