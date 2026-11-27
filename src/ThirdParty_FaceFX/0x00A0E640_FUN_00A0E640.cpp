#include "OC3Ent/Face/FxName.h"
namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
struct FxArrayBase {
    void* data; unsigned size; int unk08;
    __forceinline ~FxArrayBase() { FxFree(data, size); data = 0; unk08 = 0; size = 0; }
};
struct FxArray : FxArrayBase { FxName name; ~FxArray(); };
// Destroys the name and releases the backing allocation.
// FUNCTION: 0x00A0E640
FxArray::~FxArray() {}
} }
