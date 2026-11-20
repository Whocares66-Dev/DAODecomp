#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct RefCounted { int pad[3]; int refs; void FUN_009802B0(); };
struct Owner { RefCounted** FUN_00980870(RefCounted**, void***); };
struct Value {
 char type; char pad[3]; RefCounted* value;
 Owner* FUN_00983980(RefCounted**, RefCounted*, int);
 void FUN_00983360();
 void FUN_00983F30(RefCounted*, RefCounted*);
};
// Combines two references and stores the resulting reference.
// FUNCTION: 0x00983F30
void Value::FUN_00983F30(RefCounted* a, RefCounted* b) {
 FUN_00983980(&a, a, -1)->FUN_00980870(&b, (void***)b);
 { RefCounted* p = a; int* refs = &p->refs; --*refs; _ReadWriteBarrier(); if (*refs == 0) p->FUN_009802B0(); }
 FUN_00983360();
 value = b; type = 5; ++b->refs;
 { RefCounted* p = b; int* refs = &p->refs; --*refs; _ReadWriteBarrier(); if (*refs == 0) p->FUN_009802B0(); }
}


