#include "XMLParser3000/XMLNodeBuilder.h"
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class C> struct char_traits;
template<class C> class allocator;
class ios_base { public: ~ios_base(); void clear(int, bool); };
template<class C, class Tr = char_traits<C> > class basic_istream { public: void get(wchar_t&); basic_istream& operator>>(float&); };
template<class C, class Tr = char_traits<C> > class basic_ostream {};
template<class C, class Tr = char_traits<C>, class A = allocator<C> > class basic_stringstream { public:
 int* vb; int data[0x84/4];
 basic_stringstream();
 ~basic_stringstream() { ((ios_base*)this)->~ios_base(); }
};
template<class C, class Tr> basic_ostream<C,Tr>& operator<<(basic_ostream<C,Tr>&, const C*);
template<class T> struct vector { int pad; T* first; T* last; T* end; void insert(void*, void*, T*, T*); __forceinline void push_back(T& v) { if (size() < capacity()) { T* p = last; *p = v; last = ++p; } else { T* p = last; if (first > p) _invalid_parameter_noinfo(); struct { int a,b; } result; insert(&result, this, p, &v); } } __forceinline unsigned size() { if (!first) return 0; return last-first; } __forceinline unsigned capacity() { return first ? end-first : 0; } };
}
int __fastcall FUN_004D29C0(std::basic_istream<wchar_t>*);
unsigned char __fastcall FUN_004D29D0(std::basic_istream<wchar_t>*);
int __cdecl isdigit(int);
namespace GraphicsStructures {
class TransformBuilder : public XMLParser3000::XMLNodeBuilder { public: std::vector<float> TransformBuilder_data; void ParseFloatList(); };
}
// FUNCTION: 0x00589440
void GraphicsStructures::TransformBuilder::ParseFloatList() {
 std::basic_stringstream<wchar_t> ss;
 wchar_t ch; float v;
 const wchar_t* savedText = (const wchar_t*)XMLNodeBuilder_data.unk8;
 int state;
 std::ios_base* ios = (std::ios_base*)((char*)&ss + ss.vb[1]);
 state = *(void**)((char*)ios + 0x28) ? 0 : 4;
 ios->clear(state, false);
 std::operator<<(*(std::basic_ostream<wchar_t>*)((char*)&ss+8), savedText);
 std::basic_istream<wchar_t>& in = *(std::basic_istream<wchar_t>*)&ss;
 for (;;) {
  int d = isdigit(FUN_004D29C0(&in));
  while (!d && (wchar_t)FUN_004D29C0(&in) != L'.' && (wchar_t)FUN_004D29C0(&in) != L'-' && !FUN_004D29D0(&in)) {
   in.get(ch); d = isdigit(FUN_004D29C0(&in));
  }
  if (FUN_004D29D0(&in) == 1) break;
  in >> v;
  TransformBuilder_data.push_back(v);
 }
}

