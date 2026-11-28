// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"
#include "gfx/GFxASString.h"
#include "gfx/GRefCount.h"

struct Val8
{
    int unk0;
    GPtr<GRefCountBaseImpl> unk4;
};

typedef GASStringHash<Val8> MyHash;

// FUNCTION: 0x009272E0 std::ghash_set<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,Val8,GASStringHashFunctor> >
void Emit_009272E0(MyHash *h, const GASString &k, const Val8 &v)
{
    h->add(k, v);
    h->set_capacity(16);
}
