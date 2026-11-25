// IAttribute does not use hash_map; avoid its conflicting STL vector declaration.

namespace GUI { namespace GUIPaperdoll { class CharData; } }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x007B7860
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*> const& value) : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>>(value) {}
