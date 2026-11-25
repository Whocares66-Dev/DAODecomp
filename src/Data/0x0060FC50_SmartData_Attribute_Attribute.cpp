#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
template<> void std::vector<void*>::_Tidy() throw();
inline SmartData::IAttribute::~IAttribute() {}
namespace GUI { class HighlightInfo; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0060FC50
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
