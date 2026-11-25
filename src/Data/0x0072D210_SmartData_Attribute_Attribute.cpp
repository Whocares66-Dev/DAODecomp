#include <vector>
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

template<> void std::vector<void*>::_Tidy() throw();

inline SmartData::IAttribute::~IAttribute() {}

namespace GUI { class GeneralScoreboardEntry; }
namespace ECBase { template<class T> class ECDynArray; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072D210
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
