#include "ECBase/ECString.h"
#include <string.h>
#include "SmartData/Attribute.h"

extern ECBase::ECString g_emptyString;

unsigned int __cdecl Crc32Wide(const void *data, int length);

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> AttrMap;
typedef SmartData::Attribute<AttrMap, SmartData::NamedMemberLookup> NamedAttribute;

namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

// From src/Data/0x00403500_SmartData_IAttribute_GetMemberName.cpp
// FUNCTION: 0x00403500
void *SmartData::IAttribute::GetMemberName(unsigned int key)
{
    return &g_emptyString;
}

// folded in the exe with 0x005C6280 (SmartData::Attribute<...>::IAttribute::GetTypeTag)
int *SmartData::IAttribute::GetTypeTag()
{
    extern const int DAT_00AFFD3C;
    return const_cast<int *>(&DAT_00AFFD3C);
}

// The float attribute's type tag (the address library files this under another attribute type): the
// address of an .rdata constant. GUIDebugOptions::OnShow calls it.
// FUNCTION: 0x0072A510
template <> int *SmartData::Attribute<float>::GetTypeTag()
{
    extern const int DAT_00B190A4;
    return const_cast<int *>(&DAT_00B190A4);
}
