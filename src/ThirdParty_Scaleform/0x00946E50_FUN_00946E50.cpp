#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
typedef struct { int first, last; int* data; int single; int* FUN_00946E50(int index); } Storage;
// Expands the indexed storage and returns the requested slot.
// FUNCTION: 0x00946E50
int* Storage::FUN_00946E50(int index) {

 int last=this->last, first=this->first;
 if(index>last) {
  if(first>last) { this->last=index; this->first=index; return &this->single; }
  int oldCount=last-first+1;
  int count=index-first+1;
  if(count<oldCount+5) count=oldCount+5;
  int* p=(int*)GMemory::Alloc(count*4);
  if(this->data) { memcpy(p,this->data,oldCount*4); if(this->data) GMemory::Free(this->data); }
  else { *p=this->single; this->single=0; }
  memset(p+oldCount,0,(count-oldCount)*4);
  this->data=p; this->last=this->first+count-1;
  return p+(index-this->first);
 }
 if(index<first) {
  int oldCount=last-first+1;
  int count=last-index+1;
  if(count<oldCount+5) count=oldCount+5;
  int* p=(int*)GMemory::Alloc(count*4);
  if(this->data) { memcpy(p+(count-oldCount),this->data,oldCount*4); if(this->data) GMemory::Free(this->data); }
  else { p[count-1]=this->single; this->single=0; }
  memset(p,0,(count-oldCount)*4);
  this->first=this->last-count+1; this->data=p;
  return p+(index-this->first);
 }
 if(first<last) return this->data+(index-first);
 return &this->single;
}




