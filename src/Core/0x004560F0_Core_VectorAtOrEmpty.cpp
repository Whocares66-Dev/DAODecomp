extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { struct wstring { int pad[7]; }; }
namespace ECBase { class ECString; template<class T> class ECDynArray { public: static T s_default; }; }
class Core {
public:
 int pad0;
 std::wstring* begin;
 std::wstring* end;
 unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
 __forceinline std::wstring& ElementAt(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(begin + n); }
 template<class T> T* VectorAtOrEmpty(unsigned int index);
};
// FUNCTION: 0x004560F0
template<class T> T* Core::VectorAtOrEmpty(unsigned int index) {
 if (begin != 0) {
  if (index < size()) return (T*)&ElementAt(index);
 }
 return (T*)&ECBase::ECDynArray<ECBase::ECString>::s_default;
}
template std::wstring* Core::VectorAtOrEmpty<std::wstring>(unsigned int);
