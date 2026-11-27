#include "OC3Ent/Face/FxName.h"


class FxNameOwner : public OC3Ent::Face::FxName {
public:
    OC3Ent::Face::FxName member;
    ~FxNameOwner();
};

// Forwards destruction to its FxName member and base.
// FUNCTION: 0x00A0B930
FxNameOwner::~FxNameOwner()
{
}
