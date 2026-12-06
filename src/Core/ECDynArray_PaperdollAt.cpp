#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/HeadPreset.h"
#include "SmartData/Attribute.h"

using SmartData::Attribute;

// FUNCTION: 0x007B2780 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight >::At
template void *ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At(unsigned int);

// FUNCTION: 0x007B27F0 ECBase::ECDynArray<Attribute<float> >::At
template void *ECBase::ECDynArray<Attribute<float> >::At(unsigned int);

// FUNCTION: 0x007B2830 ECBase::ECDynArray<GUI::GUIPaperdoll::CharData* >::At
template void *ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>::At(unsigned int);
