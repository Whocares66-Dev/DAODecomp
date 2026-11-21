#include "GFxLineStyle.h"  // verified class header (tools/adopt.py)
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); };

struct Data { char data[0x28]; __forceinline ~Data(); };
struct RefCountedObject;
void __fastcall FUN_009CEB60(Data*);
void __fastcall FUN_00948990(RefCountedObject*);
void __fastcall FUN_00947A50(void*);
void __fastcall FUN_00991A30(void*);
namespace GMemory { void __stdcall Free(void*); }
__forceinline Data::~Data() { FUN_009CEB60(this); }
struct RefHolder { RefCountedObject* p; __forceinline ~RefHolder() { if (p) FUN_00948990(p); } };
struct Buffer { void* p; char pad[0x18]; __forceinline ~Buffer() { ((void (__thiscall *)(void*, int))FUN_00947A50)(this, 0); if (p) GMemory::Free(p); } };
class GFxDrawingContext : public GRefCountBaseImpl {
public:
 char pad04[0xc]; RefHolder unk10; char pad14[0x1c]; Buffer unk30; Data unk4C; GFxLineStyle unk74;
 __forceinline virtual ~GFxDrawingContext() throw() {}
};
// Destroys the embedded drawing context and releases its containing buffer.
// FUNCTION: 0x00993B80
void __fastcall FUN_00993B80(char* p) {
 ((GFxDrawingContext*)(p + 0x1c))->GFxDrawingContext::~GFxDrawingContext();
 ((void (__thiscall *)(void*, int))FUN_00991A30)(p, 0);
 if (*(void**)p) GMemory::Free(*(void**)p);
}

