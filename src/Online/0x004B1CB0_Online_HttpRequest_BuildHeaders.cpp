#include "Online/HttpRequest.h"

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x004B1CB0
void Online::HttpRequest::BuildHeaders(ECBase::ECString& out)
{
    out = g_emptyString;
    for (NameValueMap::Cursor it = headers.First(); it.second; headers.Next(it)) {
        out.append(headers.GetKey(it));
        out.append(L": ");
        out.append(headers.GetValue(it));
        out.append(L"\r\n");
    }
}
