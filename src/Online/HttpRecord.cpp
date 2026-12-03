// The original translation unit of the object 0x004750A0..0x004753C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "HttpManager.h"
#include <new>
#include <string>
#include "Online/EntitlementInfo.h"

// FUNCTION: 0x004750A0 Online::HttpRecord::~HttpRecord
// FUNCTION: 0x00475100 Online::HttpRecord::HttpRecord
#pragma inline_depth(0)
void dao_emit_HttpRecord_specials(Online::HttpRecord *dst, const Online::HttpRecord *src)
{
    new (dst) Online::HttpRecord(*src);
    dst->~HttpRecord();
}
#pragma inline_depth()

// FUNCTION: 0x00475170 Online::EntitlementInfo::EntitlementInfo
#pragma inline_depth(0)
void dao_emit_EntitlementInfo_copy(Online::EntitlementInfo *dst, const Online::EntitlementInfo *src)
{
    new (dst) Online::EntitlementInfo(*src);
}
#pragma inline_depth()
