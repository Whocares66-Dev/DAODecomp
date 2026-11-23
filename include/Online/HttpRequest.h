#pragma once
#include "Online/NameValueMap.h"

namespace Online {
// An HTTP request's settings. Constructor 0x00489640 (enabled = 1, type, two NameValueMaps, optional defaults).
// BuildHeaders 0x004B1CB0 walks the map at +0x68 ("name: value\r\n" per entry).
class HttpRequest {
public:
    HttpRequest(unsigned type, bool withDefaults);   // 0x00489640
    void AddDefaultParameters();                     // 0x004B1E30
    void BuildHeaders(ECBase::ECString& out);        // 0x004B1CB0
    void BuildQueryString(ECBase::ECString& out);    // 0x004B1D60

    unsigned char enabled;                           // +0x00
    unsigned type;                                   // +0x04
    NameValueMap parameters;                         // +0x08
    NameValueMap headers;                            // +0x68
};
}
