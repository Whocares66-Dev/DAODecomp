#include "GFxResource.h"  // verified class header (tools/adopt.py)

namespace GMemory { void __stdcall Free(void*); }
struct FUN_00916630_Stream {
 char pad[0x15]; unsigned char flag; char pad16[0x12]; int pos; int end; int unk30; unsigned char* data;
 void FUN_00915C40(int);
 char* FUN_009160B0();
 __forceinline unsigned short Read16() {
  flag=0; if (end-pos < 2) FUN_00915C40(2);
  unsigned short v=(data[pos+1]<<8)|data[pos]; pos+=2; return v;
 }
};
struct Input { char pad[0x30]; FUN_00916630_Stream stream; char pad2[0x310-0x30-sizeof(FUN_00916630_Stream)]; FUN_00916630_Stream* other; };
struct ResourceId { unsigned int id; __forceinline ResourceId(unsigned int n):id(n) {} __forceinline ResourceId(const ResourceId& n):id(n.id) {} };
struct Result { unsigned int id; GFxResource* resource; };
void FUN_00910540(FUN_00916630_Stream*, const char*, ...);
void FUN_00910350(Result*, Input*, ResourceId, char*, char*, unsigned short, unsigned short, unsigned short);
// Reads external image metadata and creates its resource.
// FUNCTION: 0x009110D0
void __stdcall FUN_009110D0(Input* input, int* tag) {
 FUN_00916630_Stream* stream = !input->other ? &input->stream : input->other;
 Result result; result.id=(input->other ? input->other : &input->stream)->Read16();
 unsigned short fmt=(input->other ? input->other : &input->stream)->Read16();
 unsigned short w=(input->other ? input->other : &input->stream)->Read16();
 unsigned short h=(input->other ? input->other : &input->stream)->Read16();
 char* exp=stream->FUN_009160B0();
 char* name=stream->FUN_009160B0();
 FUN_00910540(stream,"  DefineExternalImage: tagInfo.TagType = %d, id = 0x%X, fmt = %d, name = '%s', exp = '%s', w = %d, h = %d\n",*tag,result.id,fmt,name,exp,w,h);
 FUN_00910350(&result,input,ResourceId(result.id),name,exp,fmt,w,h);
 if (!result.id && result.resource) result.resource->Release();
 if (name) GMemory::Free(name);
 if (exp) GMemory::Free(exp);
}


