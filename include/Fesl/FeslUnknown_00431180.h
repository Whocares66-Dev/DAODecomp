#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;
struct LegacyCommand;

// Account-service interface at 0x00AE4B7C. The complete service has
// two instances of this base, with adjustor thunks in its secondary table.
class FeslUnknown_00431180
{
  public:
    virtual int vf00() = 0;
    virtual LegacyCommand *vf04(FeslUnknown_0041F960 *fields) = 0;
    virtual __forceinline ~FeslUnknown_00431180()
    {
    } // 0x00431180, scalar deleting destructor
};

typedef char FeslUnknown_00431180_size[sizeof(FeslUnknown_00431180) == 4 ? 1 : -1];

} // namespace Fesl
