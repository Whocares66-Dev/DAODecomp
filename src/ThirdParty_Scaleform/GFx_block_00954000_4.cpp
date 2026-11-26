// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

class GFxTextAllocator : public GRefCountBaseImpl {
public:
    int unk10, unk14, unk18;
    GFxTextAllocator() : unk10(0), unk14(0), unk18(1) {}
    virtual ~GFxTextAllocator() throw();
};
struct CallbackTable;
struct CallbackObject { int unk0, unk4; CallbackTable* unk8; };
struct CallbackTable { void* unk0; void (__fastcall *unk4)(CallbackObject*, int); };
struct { int pad0[4]; CallbackObject* unk10; };
// Lazily allocates a text allocator and releases the previous stored pointer.

// From src/ThirdParty_Scaleform/0x00955160_FUN_00955160.cpp
// FUNCTION: 0x00955160 std::ghash_set::add
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::add<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor> >(const GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode*,
GASStringHashFunctor>&, size_t);

// From src/ThirdParty_Scaleform/0x00955C70_FUN_00955C70.cpp
// FUNCTION: 0x00955C70 std::ghash_set::add
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::add<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref&, size_t);

// From src/ThirdParty_Scaleform/0x00956180_FUN_00956180.cpp
// FUNCTION: 0x00956180
GFxTextAllocator* __fastcall FUN_00989E90(void* object) {
    CallbackObject** slot = (CallbackObject**)((char*)object + 0xdc);
    if (!*slot) {
        GFxTextAllocator* p = (GFxTextAllocator*)GMemory::Alloc(sizeof(GFxTextAllocator));
        if (p) {
            GRefCountBaseImpl::InitNewRefCountMem(p);
            p = ::new(p) GFxTextAllocator;
        } else p = 0;
        if (*slot) (*slot)->unk8->unk4(*slot, 0);
        *slot = (CallbackObject*)p;
        return p;
    }
    return (GFxTextAllocator*)*(CallbackObject* volatile*)slot;
}

// From src/ThirdParty_Scaleform/0x00956380_FUN_00956380.cpp
// FUNCTION: 0x00956380 std::ghash_set::set
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::set<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref&);
