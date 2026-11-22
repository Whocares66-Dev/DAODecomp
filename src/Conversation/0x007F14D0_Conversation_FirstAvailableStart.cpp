#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declarations bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView
namespace Gff4 {
class ListRef { public: union { struct { void* base; unsigned int off; }; double alignment; }; };
unsigned int ReadDwordAt(void* base, unsigned int offset);
}
void _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 vector(unsigned int n);
 struct iterator { vector* owner; T* ptr; };
 iterator insert(iterator where, const T& value);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 int unk0; T* first; T* last; T* end;
 __forceinline unsigned int size() const { return first == 0 ? 0 : last-first; }
 __forceinline unsigned int capacity() const { return first == 0 ? 0 : end-first; }
 __forceinline iterator begin() { if(last < first) _invalid_parameter_noinfo(); iterator i = {this,first}; return i; }
 __forceinline iterator finish() { T* p=last; if(first > p) _invalid_parameter_noinfo(); iterator i = {this,p}; return i; }
 __forceinline T* fill(T* p, unsigned int n, const T& v) { for(;n>0;--n,++p) *p=v; return p; }
 __forceinline void push_back(const T& v) {
  if(size() < capacity()) { last=fill(last,1,v); }
  else insert(finish(),v);
 }
 __forceinline T* dataOrNull() {
  if(size() != 0) {
   T* p=first;
   if(p>last) _invalid_parameter_noinfo();
   if(p>=last) _invalid_parameter_noinfo();
   return p;
  }
  return 0;
 }
};
}
class Conversation {
public:
 char pad0[0x20];
 unsigned int GetStartingListCount();
 int FirstAvailable(unsigned int count, unsigned int* lines);
 int FirstAvailableStart();
};
// FUNCTION: 0x007F14D0
int Conversation::FirstAvailableStart() {
 char* dlg = reinterpret_cast<char*>(this)+0x20;
 unsigned int count = reinterpret_cast<Conversation*>(dlg)->GetStartingListCount();
 std::vector<unsigned int> lines(0);
 for(unsigned int i=0; i<count; ++i) {
  Gff4::StructReader reader;
  Gff4::ListRef list;
  int tmp[4];
  reinterpret_cast<Gff4::ImageView*>(dlg)->GetRootStructReader(&reader);
  void* field = ((Gff4::TemplateView*)reader.GetTemplateView(tmp))->FindFieldById(12000);
  reader.MakeListReader(&list,field);
  lines.push_back(Gff4::ReadDwordAt(list.base,list.off+4+i*4));
 }
 return FirstAvailable(count,lines.dataOrNull());
}

