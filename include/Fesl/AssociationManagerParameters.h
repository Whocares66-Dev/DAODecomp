#pragma once

#include "Fesl/FeslUnknown_0041CBF0.h"

namespace Fesl {

// TitleParameters+0x1F8, size 0xC, vftable 0x00AE3410 (four bit methods and a deleting destructor).
class AssociationManagerParameters : public FeslUnknown_0041CBF0 {
public:
    virtual void FUN_00423F30(unsigned bit, bool enabled); // 0x00423F30
    virtual bool FUN_00423F60(unsigned bit); // 0x00423F60
    virtual AssociationManagerParameters* FUN_00423F80(unsigned bit, bool enabled); // 0x00423F80
    virtual bool FUN_00423FB0(int bit) const; // 0x00423FB0
    virtual ~AssociationManagerParameters(); // 0x0041CBF0

    unsigned unk04;
    unsigned unk08;
};

typedef char AssociationManagerParameters_size[sizeof(AssociationManagerParameters) == 0xc ? 1 : -1];

} // namespace Fesl
