#include <vector>
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

template<> void std::vector<void*>::_Tidy() throw();

inline SmartData::IAttribute::~IAttribute() {}

namespace ECBase { template<class T> class ECDynArray; }
namespace GUI { class AppearanceSliderGroup; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x00738C10
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
