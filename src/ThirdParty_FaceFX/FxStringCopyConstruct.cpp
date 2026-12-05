#include "PCH/FaceFXPCH.h"
#include <new>
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxArchive.h"

// FUNCTION: 0x00A13300
void ConstructAtFxString(OC3Ent::Face::FxString *storage, const OC3Ent::Face::FxString &source)
{
    using OC3Ent::Face::FxString;
    new (storage) FxString(source, FxString::CopyBuffer());
}
