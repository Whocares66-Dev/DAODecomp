#pragma once
// Umbra::Model: base class of Umbra::OBBModel and Umbra::SphereModel in
// umbra.dll, derived from Umbra::ReferenceCount. Opaque: no member, size or
// vftable is visible in the exe; hold it by pointer only.
#include "Umbra/ReferenceCount.h"

namespace Umbra
{
class Model : public ReferenceCount
{
};
} // namespace Umbra
