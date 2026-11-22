// Supply the missing member declaration as in ReadXMLJoint.
#define AddString(arg) AddString(arg); void* GetRefAtOffset(void*, unsigned int)
#include "Gff4/FlatRef.h"
#undef AddString

namespace ECBase {
template <class K, class V>
struct ECHashMap {
    V* Find(const K& key);
};
}

// FUNCTION: 0x00A2AEB0
void* Gff4::FlatFile::GetRefAtOffset(void* out, unsigned int offset)
{
    ECBase::ECHashMap<unsigned int, unsigned short>* map =
        (ECBase::ECHashMap<unsigned int, unsigned short>*)((char*)this + 0x40);
    unsigned short* puVar1 = map->Find(offset);
    ((Gff4::FlatRef*)out)->Set(this, (unsigned int)*puVar1, offset);
    return out;
}
