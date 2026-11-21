#include <string.h>
namespace Fesl {
class Allocator {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
 virtual void* Alloc(unsigned, int); virtual void Free(void*, int);
 static Allocator* GetInstance();
};
}
struct Data { char pad[0x40]; char** unk40; int unk44; void FUN_00431710(const char** strings, int count); };
// Frees existing strings and copies up to four input strings.
// FUNCTION: 0x00431710
void Data::FUN_00431710(const char** strings, int count) {
 Data* self=this;
 int i=0; int zero=i;
 if (self->unk44 > i) {
  for (int j=i;j<self->unk44;++j) Fesl::Allocator::GetInstance()->Free(self->unk40[j],zero);
  Fesl::Allocator::GetInstance()->Free(self->unk40,2);
  self->unk40=(char**)zero; self->unk44=zero;
 }
 if (count>i) {
  if (count>4) count=4;
  self->unk40=(char**)Fesl::Allocator::GetInstance()->Alloc(count*4,zero);
  for (;i<count;++i) {
   const char* s=strings[i]; char* p;
   if (!s) p=0; else { unsigned len=(unsigned)strlen(s); p=(char*)Fesl::Allocator::GetInstance()->Alloc(len+1,0); strcpy(p,s); }
   self->unk40[i]=p;
  }
  self->unk44=count;
 }
}



