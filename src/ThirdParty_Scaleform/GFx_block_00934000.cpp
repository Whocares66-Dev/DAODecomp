// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)

// The inline GAS_Invoke0 is called out of line; its copy is emitted here.
// From src/ThirdParty_Scaleform/0x009351F0_FUN_009351F0.cpp
// FUNCTION: 0x009351F0 GAS_Invoke0
bool (*EmitInvoke0)(const GASValue &, GASValue *, GASObjectInterface *, GASEnvironment *) = &GAS_Invoke0;

// GASEnvironment::RecursionGuardHash's container::remove_alt<const void *>. Written on the real template
// (`template void GASEnvironment::RecursionGuardHash::container::remove_alt<const void *>(const void *const &);`)
// it compiles to the same bytes, but its entry copy (ghashset_entry's copy constructor) is folded into
// 0x00933D70, which the address library names only Math::Vector4f's copy constructor; the local form below
// keeps that name until the library records the fold.
struct RecursionGuardTable
{
    int count;
    unsigned mask;
    Math::VectorUA4f entries[1];
};
struct RecursionGuardSet
{
    RecursionGuardTable *table;
    void FUN_009364A0(const unsigned *key);
};

// From src/ThirdParty_Scaleform/0x009364A0_FUN_009364A0.cpp
// FUNCTION: 0x009364A0
void RecursionGuardSet::FUN_009364A0(const unsigned *key)
{
    RecursionGuardTable *t = table;
    if (!t)
        return;
    unsigned mask = t->mask;
    unsigned hash = *key;
    unsigned current = hash & mask;

    Math::VectorUA4f *entry = &t->entries[current];
    if (reinterpret_cast<int &>(entry->x) == -2 || (reinterpret_cast<int &>(entry->y) & mask) != current)
        return;
    unsigned index = current;
    int previous = -1;

    while ((reinterpret_cast<int &>(entry->y) & mask) != index || reinterpret_cast<int &>(entry->y) != hash)
    {
        previous = current;
        current = reinterpret_cast<int &>(entry->x);
        if (current == -1)
            return;
        entry = &t->entries[current];
    }
    if (index == current)
    {
        if (reinterpret_cast<int &>(entry->x) != -1)
        {
            Math::VectorUA4f *src = &t->entries[reinterpret_cast<int &>(entry->x)];
            reinterpret_cast<int &>(entry->x) = -2;
            entry->VectorUA4f::VectorUA4f(src);
            entry = src;
        }
    }
    else
    {
        reinterpret_cast<int &>(t->entries[previous].x) = reinterpret_cast<int &>(entry->x);
    }
    reinterpret_cast<int &>(entry->x) = -2;
    --table->count;
}

// From src/ThirdParty_Scaleform/0x00936610_FUN_00936610.cpp
// FUNCTION: 0x00936610 std::ghash_set<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf> >::check_expand
template void GASStringHash<GASFunctionRef>::container::check_expand();
