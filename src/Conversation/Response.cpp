#include <Response.h>

// From src/Conversation/0x0068D2A0_Response_Response.cpp
// FUNCTION: 0x0068D2A0
Response::Response(const ECBase::ECString& text, int icon) : attrStr(text), attrInt(icon)
{
    AddNamedMember(L"Text", &attrStr);
    AddNamedMember(L"Icon", &attrInt);
}

// From src/Conversation/0x0068D420_Response_Response.cpp
// FUNCTION: 0x0068D420 Response::~Response
void EmitResponseDestructor(Response* object)
{
    object->Response::~Response();
}
