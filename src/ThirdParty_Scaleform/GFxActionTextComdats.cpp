// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

#pragma inline_depth(0)
void EmitGFxActionTextComdats(GASString *s, GTL::ghash<GASBuiltinType, GPtr<GASObject> > *m, GASBuiltinType k,
                              const GPtr<GASObject> &v)
{
    s->~GASString();
    m->set(k, v);
    m->add(k, v);
}
#pragma inline_depth()

// FUNCTION: 0x0091F910 GASString::~GASString

// FUNCTION: 0x00922D40 std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::operator=

// FUNCTION: 0x00928250 std::ghash_set<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_hashf,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_althashf,std::ghashset_entry<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_hashf> >::add<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_ref>
