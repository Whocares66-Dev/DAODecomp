#include <list>
#include <string>
#include <vector>
#include <utility>
template<> std::basic_string<wchar_t>::~basic_string();
namespace Math { struct Vector4f { float x,y,z,w; }; }
template<class T> class StringMap { public: ~StringMap(); int data[3]; bool operator==(const StringMap&) const; bool operator<(const StringMap&) const; };
// FUNCTION: 0x0056EEC0 std::list::clear
template class std::list<std::pair<std::wstring, StringMap<std::vector<Math::Vector4f> > > >;
