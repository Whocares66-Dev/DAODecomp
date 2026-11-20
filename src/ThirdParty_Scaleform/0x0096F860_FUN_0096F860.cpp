#include <stddef.h>
__forceinline void* __cdecl operator new(size_t, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int a,b,c; GRefCountBaseImpl() throw(); bool SetRefCountMode(unsigned int); };
int** __fastcall FUN_0090F280(int**);
class GASActionBufferData : public GRefCountBaseImpl { public: volatile int a; int b,c; int* d; __forceinline GASActionBufferData() throw() : a(0),b(0),c(0) { FUN_0090F280(&d); SetRefCountMode(1); } void FUN_00936A50(void*); };
class GStream { public: char pad[0x15]; char flag; char pad2[0x12]; int pos,end; char pad3[4]; unsigned char* data; void FUN_00915C40(int); };
void FUN_00933CB0(GStream*, const char*, ...);
template<class T> class GArrayDataBase { public: T* data; unsigned size,capacity; void Resize(unsigned); };
class GFxButton { public: unsigned value; GArrayDataBase<GASActionBufferData*> actions; void FUN_0096F860(GStream*,int); };
// Reads button actions and appends an action buffer.
// FUNCTION: 0x0096F860
void GFxButton::FUN_0096F860(GStream* stream, int type) {
 if(type == 7) value=8;
 else { stream->flag=0; if(stream->end-stream->pos<2) stream->FUN_00915C40(2); unsigned short v=(stream->data[stream->pos+1]<<8)|stream->data[stream->pos]; stream->pos+=2; value=v; }
 FUN_00933CB0(stream,"-- actions in button\n");
 GASActionBufferData* p=(GASActionBufferData*)GMemory::Alloc(0x20);
 if(p) { ((int*)p)[1]=0x56471e89; ((int*)p)[2]=0x9fe1234a; p=new(p) GASActionBufferData; } else p=0;
 p->FUN_00936A50(stream);
 GArrayDataBase<GASActionBufferData*>* a=&actions; unsigned n=a->size+1; a->Resize(n); a->data[n-1]=p;
}


