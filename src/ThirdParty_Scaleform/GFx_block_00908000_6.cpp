#include <setjmp.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "GFxState.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"

extern "C" void jpeg_destroy(void*);
extern "C" void* jpeg_read_coefficients(void*);
class GJPEGInputImpl_jpeglib {
public:
    int pad0[2]; int unk08[191]; jmp_buf* unk304; char unk308; char unk309;
    int FUN_0090AAE0(void** out);
};
// Reads JPEG coefficients, handling a decoder error through the jump buffer.

struct GFxInterface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual unsigned f4(int); };
struct Pair { GFxInterface* object; int value; };
struct EntryValue { int flag; void* source; bool FUN_0090B110(int*); };
namespace Math {  }
struct Entry { int next; unsigned hash; EntryValue state; };
struct Table { int count; unsigned mask; Entry entries[1]; };
// Removes a matching entry from the hash table.

struct Object {
    int pad0[6];
    GFxResource* volatile ref;
    int pad1[3];
    GEvent event;
    GFxResource* GetRef();
};
// Returns and retains the object stored at +0x18 after waiting on its event at +0x28.

// From src/ThirdParty_Scaleform/0x0090AAE0_FUN_0090AAE0.cpp
// FUNCTION: 0x0090AAE0
int GJPEGInputImpl_jpeglib::FUN_0090AAE0(void** out)
{
    if (!unk309) {
        if (setjmp(*unk304)) {
            jpeg_destroy(&unk08);
            unk308 = 0;
            unk309 = 1;
        } else {
            *out = jpeg_read_coefficients(&unk08);
            return 1;
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090B410_FUN_0090B410.cpp
// FUNCTION: 0x0090B410
void __fastcall FUN_0090B410(Table** self, void*, Pair* key) {
 if (*self) {
  unsigned hash = key->object ? key->object->f4(key->value) : 0;
  unsigned current = (*self)->mask & hash;
  Entry* entry = &(*self)->entries[current];
  if (entry->next != -2 && entry->hash == current) {
   unsigned target = current;
   unsigned previous = -1;

   while (entry->hash != target || !entry->state.FUN_0090B110((int*)key)) {
    previous = current;
    current = entry->next;
    if (current == -1) return;
    entry = &(*self)->entries[current];
   }
   if (target == current) {
    if (entry->next != -1) {
     Entry* next = &(*self)->entries[entry->next];
     entry->next = -2;
     ((Math::VectorUA4f*)entry)->Math::VectorUA4f::VectorUA4f(next);
     entry = next;
    }
   } else {
    Table* table = *(Table* volatile*)self;
    table->entries[previous].next = *(volatile int*)&entry->next;
   }
   entry->next = -2;
   --(*self)->count;
  }
 }
}

// From src/ThirdParty_Scaleform/0x0090B830_FUN_0090B830.cpp
// FUNCTION: 0x0090B830
GFxResource* Object::GetRef() {
    event.Wait(-1);
    if (ref) ref->AddRef();
    return ref;
}
