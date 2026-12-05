#include "PCH/GraphicsPCH.h"
#include "WStringMap.h"
#include "Gff4/FlatRef.h"

typedef WStringMap<Gff4::FlatRef> FlatRefMap;
typedef FlatRefMap::Map::_Mybase FlatRefTree;

namespace
{
struct FlatRefMapKeyAccess : FlatRefTree
{
    using FlatRefTree::_Key;
};
} // namespace

// The checked lower_bound iterator is built inline from the tree's node search.
// FUNCTION: 0x00599C90 std::_Tree::_Lbound
template __declspec(noinline) FlatRefTree::_Nodeptr FlatRefTree::_Lbound(const FlatRefTree::key_type &) const;

// FUNCTION: 0x0059D180
template <> Gff4::FlatRef &FlatRefMap::operator[](const ECBase::ECString &key)
{
    Map::iterator where = map.lower_bound(key);
    if (where == map.end() || map.key_comp()(key, FlatRefMapKeyAccess::_Key(where._Mynode())))
    {
        Gff4::FlatRef value;
        value.file = 0;
        where = map.insert(where, Map::value_type(key, value));
    }
    return where->second;
}

// WStringMap<Gff4::FlatRef>::WStringMap on the real WStringMap.h (std::map's
// head node comes from the real <map>).

// FUNCTION: 0x0059D3B0
template <> inline __declspec(noinline) WStringMap<Gff4::FlatRef>::WStringMap(Gff4::FlatRef v)
{
    defaultValue.file = 0;
    defaultValue = v;
}

void dao_emit_WStringMap_FlatRef_ctor(WStringMap<Gff4::FlatRef> *p, Gff4::FlatRef v)
{
    new (p) WStringMap<Gff4::FlatRef>(v);
}
