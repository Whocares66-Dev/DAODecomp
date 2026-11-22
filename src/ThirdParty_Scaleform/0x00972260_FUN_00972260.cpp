#include "GFxResource.h"  // verified class header (tools/adopt.py)
inline GFxResource::~GFxResource() {}
namespace GMemory { void __stdcall Free(void*); }
class GFxButtonCharacterDef;
struct Array14 { void* data; int a, b; void FUN_0096F3B0(int); ~Array14() throw() { FUN_0096F3B0(0); if (data) GMemory::Free(data); } };
struct Array20 { void* data; int a, b; void FUN_0096F930(int); ~Array20() throw() { FUN_0096F930(0); if (data) GMemory::Free(data); } };
struct Item { void FUN_0096FA10(); };
class GFxButtonCharacterDef : public GFxResource { public: char pad[0x8]; Array14 a; Array20 b; Item* item; void* unk30; virtual ~GFxButtonCharacterDef() throw(); virtual int vf08(); };
// Destroys button data and its owned arrays.
// FUNCTION: 0x00972260
GFxButtonCharacterDef::~GFxButtonCharacterDef() throw() { Item* p = item; if (p) { p->FUN_0096FA10(); GMemory::Free(p); } GMemory::Free(unk30); }

