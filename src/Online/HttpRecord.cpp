// The original translation unit of the object 0x004750A0..0x004753C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "HttpManager.h"
#include <string>
#include "Online/EntitlementInfo.h"

// FUNCTION: 0x004750A0
Online::HttpRecord::~HttpRecord()
{
}

// FUNCTION: 0x00475100
Online::HttpRecord::HttpRecord(const Online::HttpRecord &other)
    : isPost(other.isPost), type(other.type), body(other.body), headers(other.headers)
{
}

// FUNCTION: 0x00475170
Online::EntitlementInfo::EntitlementInfo(const EntitlementInfo &src)
    : w00(src.w00), unk1c(src.unk1c), unk20(src.unk20), w24(src.w24)
{
}
