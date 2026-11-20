namespace std {
struct wstring { int pad[7]; wstring(const wstring&); ~wstring(); };
template<class T> struct vector { int pad[6]; vector(const vector&); ~vector(); };
template<class A,class B> struct pair { A first; B second; pair(const A&,const B&); };
}
namespace Math { struct Vector4f { float x,y,z,w; }; }
template<class T> struct StringMap { int pad[23]; StringMap(const StringMap&); ~StringMap(); };
// FUNCTION: 0x0056EE60 std::pair<std::wstring,StringMap<std::vector<Math::Vector4f>>>::pair
std::pair<std::wstring, StringMap<std::vector<Math::Vector4f> > >::pair(const std::wstring& key, const StringMap<std::vector<Math::Vector4f> >& map)
    : first(key), second(map) {}
