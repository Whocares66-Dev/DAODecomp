// The original translation unit of the object 0x004EBB60..0x004EBB70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "M2DA.h"

template __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair();

#include "Gff4/StructReader.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Gff4::StructReader> &v, unsigned int n)
{
    v.resize(n, Gff4::StructReader(0, 0, 0));
}

template <class T> __forceinline void ECDynArrayResize(std::vector<T> &v, unsigned int n, const Gff4::StructReader *)
{
    v.resize(n, Gff4::StructReader(0, 0, 0));
}

} // namespace ECBase

template void ECBase::ECDynArray<Gff4::StructReader>::Clear(bool);

// From src/Resources/0x004EBB60_M2DA_ClearCounts.cpp
// FUNCTION: 0x004EBB60
void M2DA::ClearCounts()
{
    columnCount = 0;
    rowCount = 0;
    isLoaded = 0;
}
