#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
namespace GMemory { void __stdcall Free(void*); }

class CInstancePhysicsNode { public: int refs; void ClearPhysicsActor(); };
struct FUN_0097B320_t { void ReleasePair(); };

template<class T> class GFxLogBase { public: int pad[3]; virtual ~GFxLogBase() throw(); };
class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> { public: char pad20[0x4c]; virtual ~GFxCharacter() throw(); };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
struct ResourcePtr { GFxResource* p; ~ResourcePtr() throw() { if (p) p->Release(); } };
struct PhysicsPtr { CInstancePhysicsNode* p; ~PhysicsPtr() throw() { CInstancePhysicsNode* q = p; if (q && --q->refs <= 0) { ((FUN_0097B320_t*)q)->ReleasePair(); GMemory::Free(q); } } };
struct HashSet { int unk0; void FUN_0097F2A0(); ~HashSet() throw() { FUN_0097F2A0(); } };
class GFxASCharacter : public GFxCharacter, public GASObjectInterface { public: ResourcePtr resource; PhysicsPtr physics; int unk7c, unk80; void* unk84; HashSet unk88; virtual ~GFxASCharacter() throw(); };
// Clears character resources and destroys its base objects.
// FUNCTION: 0x0097F850
GFxASCharacter::~GFxASCharacter() throw() { if (physics.p) physics.p->ClearPhysicsActor(); if (unk84) GMemory::Free(unk84); }

