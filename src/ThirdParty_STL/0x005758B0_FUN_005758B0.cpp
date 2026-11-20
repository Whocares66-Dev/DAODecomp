#include <stddef.h>
#include <string.h>
struct _Cvtvec;
extern "C" size_t __cdecl _Mbrtowc(wchar_t*, const char*, size_t, int*, _Cvtvec*);
namespace std {
template<class E, class B, class S> class codecvt {
public:
 char pad[8]; _Cvtvec* unused;
 int FUN_005758B0(int* state, const char* first, const char* last, const char*& next, wchar_t* dest, wchar_t* end, wchar_t*& destnext);
};
}
// Converts a multibyte range into wide characters.
// FUNCTION: 0x005758B0
template<> int std::codecvt<wchar_t,char,int>::FUN_005758B0(int* state, const char* first, const char* last, const char*& next, wchar_t* dest, wchar_t* end, wchar_t*& destnext) {
 next = first;
 destnext = dest;
 int result = next != last;
 while (next != last && destnext != end) {
  size_t n = _Mbrtowc(destnext, next, last-next, state, (_Cvtvec*)((char*)this+8));
  switch (n) { case (size_t)-2: next = last; return result; case (size_t)-1: return 2; }
  if (n == 0) { if (*destnext == 0) { n = strlen(next)+1; goto check; } }
  else { check: if (n == (size_t)-3) n = 0; }
  next += n;
  ++destnext;
  result = 0;
 }
 return result;
}

