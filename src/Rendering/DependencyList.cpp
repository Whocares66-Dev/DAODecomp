#include "GraphicsStructures/DependencyList.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

typedef GraphicsStructures::DependencyList::DependencyMap DependencyMap;
template __declspec(noinline) DependencyMap::Iterator DependencyMap::Base::_Mybase::lower_bound(
    const wchar_t *const &key);

// 0x005ABAF0 returns a cursor containing both the checked STL iterator and a
// found flag. The address library labels it as the STL's iterator-only find.
// FUNCTION: 0x005ABAF0
DependencyMap::Cursor GraphicsStructures::DependencyList::FindDependency(const wchar_t *const &key)
{
    DependencyMap::Cursor result;
    DependencyMap::Iterator entry = dependencies.lower_bound(key);
    if (entry != dependencies.end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}

// FUNCTION: 0x005ABB60
DependencyEntry GraphicsStructures::DependencyList::FindNoCase(const ECBase::ECString &key)
{
    const wchar_t *lower;
    DependencyMap::Cursor result = FindDependency((lower = key.ToLowerAscii().c_str(), lower));
    if (result.second)
        return result.first->second;
    return DependencyEntry();
}
