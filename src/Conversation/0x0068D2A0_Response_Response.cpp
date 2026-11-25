#include "Response.h"

// FUNCTION: 0x0068D2A0
Response::Response(const ECBase::ECString& text, int icon) : attrStr(text), attrInt(icon)
{
    AddNamedMember(L"Text", &attrStr);
    AddNamedMember(L"Icon", &attrInt);
}
