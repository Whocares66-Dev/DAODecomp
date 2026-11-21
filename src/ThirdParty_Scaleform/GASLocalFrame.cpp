#include "../../include/GASLocalFrame.h"
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Array { GASLocalFrame** data; unsigned size; void FUN_00951840(unsigned); };
struct RefOps { void (__fastcall *add)(GASLocalFrame*); void (__fastcall *release)(GASLocalFrame*, int); };
// FUNCTION: 0x00938F40
GASLocalFrame::~GASLocalFrame() throw() {
 ((Value*)b)->~Value();
 ((Value*)a)->~Value();
 entry.FUN_0099E960();
 Object *q = container.p;
 if (q) ((void (__fastcall *)(Object *, int))q->vtable[1])(q, 0);
 container.FUN_00924F90();
}
// FUNCTION: 0x00939360
GASLocalFrame* __fastcall GASLocalFrame::FUN_00939360(char* p) {
 void* mem=GMemory::Alloc(0x4c);
 GASLocalFrame* frame;
 if (mem) { ((int*)mem)[1]=0x56471e89; ((int*)mem)[2]=0x9fe1234a; frame=new(mem) GASLocalFrame; } else frame=0;
 Array* a=(Array*)(p+0xd8); unsigned n=a->size+1; a->FUN_00951840(n);
 GASLocalFrame** slot=&a->data[n-1];
 if(frame) ((RefOps*)frame->unk8)->add(frame);
 if(*slot) ((RefOps*)(*slot)->unk8)->release(*slot,0);
 *slot=frame;
 if(frame) ((RefOps*)frame->unk8)->release(frame,0);
 return frame;
}

