#include <string.h>
#include <new>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
template<class T> struct FxArrayBase {
 T* data; unsigned capacity, size;
 __forceinline FxArrayBase(unsigned n, bool terminated = false) {
   T* p;
   if (!n) p=0;
   else { if (terminated) ++n; if (!n) p=0; else p=(T*)FxAlloc(n*sizeof(T)); }
   data=p; capacity=n; size=0;
 }
 ~FxArrayBase();
};
struct FxString {
 FxArrayBase<char> buffer;
 __forceinline FxString(const FxString& s) : buffer(s.buffer.size, true) {
   buffer.size=Copy(buffer.data,s.buffer.data,s.buffer.size,s);
   if(buffer.size) buffer.data[buffer.size]=0;
 }
 static __forceinline unsigned Copy(char* d,const char* p,unsigned n,const FxString& s) { memcpy(d,p,n); return s.buffer.size; }
 ~FxString();
};
template<class T> struct FxArray : FxArrayBase<T> { FxArray(const FxArray&); };
// Copies an array of strings and their contents.
// FUNCTION: 0x00A133E0
template<> FxArray<FxString>::FxArray(const FxArray& other) : FxArrayBase<FxString>(other.size) {
 while(size < other.size) {
   const FxString* src = other.data + size; FxString* dst = data + size;
   new (dst) FxString(*src); ++size;
 }
}
}}
