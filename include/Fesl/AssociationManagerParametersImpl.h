#pragma once

#include "Fesl/AssociationManagerParameters.h"

namespace Fesl
{

// TitleParametersImpl+0x1F8, size 0xC, vftable 0x00AE3410 (four bit methods and a
// deleting destructor).
class AssociationManagerParametersImpl : public AssociationManagerParameters
{
  public:
    __forceinline AssociationManagerParametersImpl() : flags04(0), flags08(0)
    {
    }
    virtual void FUN_00423F30(unsigned bit, bool enabled);                              // 0x00423F30
    virtual bool FUN_00423F60(unsigned bit);                                            // 0x00423F60
    virtual AssociationManagerParametersImpl *FUN_00423F80(unsigned bit, bool enabled); // 0x00423F80
    virtual bool FUN_00423FB0(int bit) const;                                           // 0x00423FB0

    union {
        unsigned flags04;
        struct
        {
            unsigned : 3;
            unsigned recentPlayersPresence : 1;
        };
    };

    __forceinline bool HasRecentPlayersPresence() const
    {
        return recentPlayersPresence ? true : false;
    }

    unsigned flags08;
};

typedef char AssociationManagerParameters_size[sizeof(AssociationManagerParametersImpl) == 0xc ? 1 : -1];

} // namespace Fesl
