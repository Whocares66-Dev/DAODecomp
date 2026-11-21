void __cdecl _invalid_parameter_noinfo();
namespace Graphics { struct MaterialSamplerState { int data[17]; }; }
namespace std {
template<class T> class vector {
public:
 int unk0; T* first; T* last;
 void GetRange(void** begin, void** end);
};
}
template<class T> struct CheckedIterator {
 const std::vector<T>* cont; T* ptr;
 __forceinline CheckedIterator(T* p, const std::vector<T>* c) {
  if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
  cont=c; ptr=p;
 }
 __forceinline CheckedIterator operator-(int off) const {
  CheckedIterator tmp=*this;
  if (!(tmp.cont != 0)) _invalid_parameter_noinfo();
  if (!(tmp.ptr-off <= tmp.cont->last && tmp.ptr-off >= tmp.cont->first)) _invalid_parameter_noinfo();
  tmp.ptr-=off; return tmp;
 }
 __forceinline T& operator*() const {
  if (!(cont != 0)) _invalid_parameter_noinfo();
  if (!(ptr < cont->last)) _invalid_parameter_noinfo();
  return *ptr;
 }
};
// FUNCTION: 0x004FBEE0
template<> void std::vector<Graphics::MaterialSamplerState>::GetRange(void** begin, void** end) {
 if (first != 0) {
  int diff=(int)last-(int)first;
  if (diff / 0x44 != 0) {
   CheckedIterator<Graphics::MaterialSamplerState> b(first,this);
   *begin=&*b;
   CheckedIterator<Graphics::MaterialSamplerState> e(last,this);
   *end=&*(e-1)+1;
   return;
  }
 }
 *begin=0; *end=0;
}
