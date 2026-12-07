#include "ECBase/ECString.h"
#include <string.h>
#include "SmartData/Attribute.h"

extern ECBase::ECString g_emptyString;

unsigned int __cdecl Crc32Wide(const unsigned char *data, int length);

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> AttrMap;
typedef SmartData::Attribute<AttrMap, SmartData::NamedMemberLookup> NamedAttribute;

namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

// folded in the exe with 0x005C6280 (SmartData::Attribute<...>::IAttribute::GetTypeTag)
int *SmartData::IAttribute::GetTypeTag()
{
    extern const int DAT_00AFFD3C;
    return const_cast<int *>(&DAT_00AFFD3C);
}
