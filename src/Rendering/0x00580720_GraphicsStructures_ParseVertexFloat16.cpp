namespace std {
template<class C> struct char_traits {};
template<class C> struct allocator {};
class ios_base { public: void clear(int, bool); ~ios_base(); };
template<class C, class T> class basic_istream { public: void get(C&); basic_istream& operator>>(float&); };
template<class C, class T> class basic_ostream {};
template<class C, class T, class A> class basic_stringstream : public ios_base { public: int* vb; int pad[33]; basic_stringstream(); };
template<class C, class T> basic_ostream<C,T>& operator<<(basic_ostream<C,T>&, const C*);
}
typedef std::basic_istream<wchar_t,std::char_traits<wchar_t> > Input;
typedef std::basic_ostream<wchar_t,std::char_traits<wchar_t> > Output;
typedef std::basic_stringstream<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > Stream;
unsigned char __fastcall FUN_004D29D0(Input*);
int __fastcall FUN_004D29C0(Input*);
int __cdecl isdigit(int);
namespace Math { void __cdecl FloatsToHalfFloats(unsigned short*, const float*, unsigned int); }
namespace GraphicsStructures {
// FUNCTION: 0x00580720
int __cdecl ParseVertexFloat16(const wchar_t* text, void* out, int count) {
 int n;
 Stream ss;
 std::ios_base* ios = (std::ios_base*)((char*)&ss + ss.vb[1]);
 int st = *(int*)((char*)ios + 0x28);
 int state = st ? 0 : 4;
 ios->clear(state, false);
 std::operator<<(*(Output*)((char*)&ss + 8), text);
 int i = count;
 n = 0;
 for (;;) {
  while (!FUN_004D29D0((Input*)&ss)) {
   if (isdigit(FUN_004D29C0((Input*)&ss)) || (wchar_t)FUN_004D29C0((Input*)&ss) == L'.' || (wchar_t)FUN_004D29C0((Input*)&ss) == L'-') break;
   wchar_t ch; ((Input*)&ss)->get(ch);
  }
  if (FUN_004D29D0((Input*)&ss) == 1) return n * i * 2;
  int bytes;
  if (i > 0) {
   unsigned short* p = (unsigned short*)out;
   do { float v; *((Input*)&ss) >> v; Math::FloatsToHalfFloats(p, &v, 1); ++p; } while (--i);
  i = (volatile int&)count;
  bytes = i * 2;
  } else { bytes = i * 2; }
  ++n; out = (char*)out + bytes;
 }
}
}

