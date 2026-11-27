#include <memory>
#include <vector>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
void __cdecl _invalid_parameter_noinfo();



typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrU;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrI;





// FUNCTION: 0x0076B610
void ECBase::ECDynArray<AttrU>::Clear(bool release)
{
    if (release) {
        this->clear();
        std::vector<AttrU>().swap(*this);
    }
    else if (!this->empty()) {
        this->resize(0);
    }
}
