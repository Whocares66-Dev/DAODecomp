#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <utility>

typedef std::pair<ECBase::ECString, ECBase::ECString> StringPair;

// FUNCTION: 0x005B7170
template<>
void* ECBase::ECDynArray<StringPair>::At(unsigned int index)
{
    return GetOrDefault(index);
}
