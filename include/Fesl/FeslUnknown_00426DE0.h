#pragma once
#include "Fesl/FeslUnknown_00421660.h"

class ServiceHubImpl;

namespace Fesl
{

class FeslUnknown_0041F960;

// The chunk service has primary table 0x00AE39E4 and secondary table
// 0x00AE39D4. Its constructor registers GetNextChunk and ExpireAllChunks.
class FeslUnknown_00426DE0 : public FeslUnknown_00431180, public FeslUnknown_00421660
{
  public:
    explicit FeslUnknown_00426DE0(::ServiceHubImpl *hub) throw(); // 0x00426DE0
    virtual int vf00();                                               // Folded service selector.
    virtual LegacyCommand *vf04(FeslUnknown_0041F960 *fields);        // 0x00426E50
    virtual __forceinline ~FeslUnknown_00426DE0()
    {
    }
    virtual void FUN_00426F00(FeslUnknown_0041F960 *fields); // 0x00426F00
    virtual void FUN_00426F30(FeslUnknown_0041F960 *fields); // 0x00426F30
};

typedef char FeslUnknown_00426DE0_size[sizeof(FeslUnknown_00426DE0) == 0xC ? 1 : -1];

} // namespace Fesl
