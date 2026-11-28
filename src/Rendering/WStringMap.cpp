#include "WStringMap.h"
#include "Gff4/FlatRef.h"

// WStringMap<Gff4::FlatRef>::WStringMap on the real WStringMap.h (std::map's
// head node comes from the real <map>).

// FUNCTION: 0x0059D3B0
template <> WStringMap<Gff4::FlatRef>::WStringMap(Gff4::FlatRef v)
{
    defaultValue.file = 0;
    defaultValue = v;
}
