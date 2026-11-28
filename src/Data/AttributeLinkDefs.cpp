#include "SmartData/Attribute.h"

// Shared pointer-value getter at 0x0053CC40, called by GetFirstObjectMaterial.
template <> void *SmartData::Attribute<void *>::Get() throw()
{
    return value;
}
