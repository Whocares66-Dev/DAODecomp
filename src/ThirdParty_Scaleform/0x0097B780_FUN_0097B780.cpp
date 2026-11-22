#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLogBase.h"  // verified class header (tools/adopt.py)


class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> {
public:
    virtual ~GFxCharacter() throw();
    virtual bool vf04();
};

// FUNCTION: 0x0097B780
GFxCharacter::~GFxCharacter() throw() {
}
