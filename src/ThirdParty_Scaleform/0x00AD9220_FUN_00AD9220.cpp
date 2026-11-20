// Candidate for 0x00AD9220 FUN_00AD9220.
// The original stores the KeyInterface vftable into the absolute global 0x00C1B7B0
// and never touches ecx: the vptr store of an inlined, empty, virtual destructor
// on an object at that constant address.

namespace GFxResourceKey {
class KeyInterface {
public:
    virtual ~KeyInterface() {}
};
}

// FUNCTION: 0x00AD9220
void GFxResourceKey_KeyInterface_dtor_at_c1b7b0()
{
    ((GFxResourceKey::KeyInterface*)0x00C1B7B0)->GFxResourceKey::KeyInterface::~KeyInterface();
}
