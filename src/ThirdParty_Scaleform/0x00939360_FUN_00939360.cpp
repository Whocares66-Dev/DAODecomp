#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GRefCountBaseImpl { GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl(); int unk4; int unk8; int unkC; };
struct GASLocalFrame : GRefCountBaseImpl { int a[7]; char b; char pad[15]; char c; char pad2[15]; GASLocalFrame() throw() { for (int i=0;i<7;i++) a[i]=0; b=0; c=0; } virtual ~GASLocalFrame(); };
struct Array { GASLocalFrame** data; unsigned size; void FUN_00951840(unsigned); };
struct RefOps { void (__fastcall *add)(GASLocalFrame*); void (__fastcall *release)(GASLocalFrame*, int); };
// Allocates a local frame and appends it to the frame array.
// FUNCTION: 0x00939360
GASLocalFrame* __fastcall FUN_00939360(char* p) {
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


