#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)
namespace OC3Ent { namespace Face {
class FxObject { public: virtual ~FxObject(); FxObject(); };
class FxRefObject : public FxObject { public: int FxUseAllocator; FxRefObject(); };
class FxRefString : public FxRefObject { public: FxString unk08; FxRefString(); };
} }
// Initializes an empty reference string.
// FUNCTION: 0x00A0FEA0
OC3Ent::Face::FxRefString::FxRefString() : FxRefObject(), unk08() {}

