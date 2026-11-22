#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct RCPtr { int* p; void FUN_0090F970(const char*); };
struct CharacterPath : GRefCountBaseImpl { void FUN_0097B3D0(RCPtr*); };
struct RefObj { const char* text; void* owner; int unk8; int refs; void FUN_009802B0(); };
struct StringView { const char* data; unsigned size; };
struct Context { RefObj* FUN_009803E0(StringView); };
struct Holder { int pad[2]; RefObj* first; RefObj* second; };
namespace GMemory { void __stdcall Free(void*); }
int** __fastcall FUN_0090F280(int**);
// Updates the retained objects and builds their qualified name.
// FUNCTION: 0x0097B950
void __fastcall FUN_0097B950(Holder* self, void*, RefObj** input, CharacterPath* parent) {
 RefObj* obj = *input;
 ++obj->refs;
 RefObj* old = self->first;
 if (--old->refs == 0) old->FUN_009802B0();
 self->first = obj;
 RCPtr name;
 FUN_0090F280(&name.p);
 if (parent) { parent->FUN_0097B3D0(&name); name.FUN_0090F970("."); }
 name.FUN_0090F970(self->first->text);
 RefObj* source = *input; Context* context = (Context*)source->owner; int* q = name.p; unsigned len = *q & 0x7fffffff; StringView view; view.size = len; view.data = reinterpret_cast<char*>(q) + 12; RefObj* next = context->FUN_009803E0(view);
 next->refs += 2;
 old = self->second;
 if (--old->refs == 0) old->FUN_009802B0();
 self->second = next;
 if (--next->refs == 0) next->FUN_009802B0();
 int* p = name.p;
 if (InterlockedExchangeAdd((LONG*)(p+2), -1) - 1 == 0) GMemory::Free(p);
}





