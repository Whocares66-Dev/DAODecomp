#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxPhonemeMap.h"

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BDA0;
FxClass* CreateFxObjectClass();
FxObject* FUN_00A17860();

extern FxClass* DAT_00C4BDCC;
FxClass* CreateFxPhonemeMapClass();

// FUNCTION: 0x00A17350
template<>
void FxArray<FxPhonemeMap::Record>::Clear()
{
    FxPhonemeMap::Record* end = data + count;
    for (FxPhonemeMap::Record* record = data; record != end; ++record) {
        if (record)
            record->~Record();
    }
    FxFree(data, capacity * sizeof(FxPhonemeMap::Record));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A173B0
template<>
FxArray<FxName>::~FxArray()
{
    FxName* end = data + count;
    for (FxName* name = data; name != end; ++name) {
        if (name)
            name->~FxName();
    }
    FxFree(data, capacity * sizeof(FxName));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A17720
template<>
inline FxArray<FxPhonemeMap::Record>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A17730
FxPhonemeMap::~FxPhonemeMap()
{
}

// FUNCTION: 0x00A17860
FxObject* CreatePhonemeMap()
{
    return new FxPhonemeMap;
}

// FUNCTION: 0x00A178D0
FxClass* CreateFxPhonemeMapClass()
{
    return new FxClass("FxPhonemeMap", 0,
        DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = CreateFxObjectClass()),
        sizeof(FxPhonemeMap), FUN_00A17860);
}

}
}
