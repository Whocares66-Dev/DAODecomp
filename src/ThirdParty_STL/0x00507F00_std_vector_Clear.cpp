#include <vector>
namespace Math { struct Vector4f { int v[4]; Vector4f& operator=(const Vector4f& o) { for(int i=0;i<4;i++) v[i]=o.v[i]; return *this; } Vector4f(const Vector4f&) {} Vector4f() {} }; }
class Core { public: template<class T> void VectorClear(bool release); };
// FUNCTION: 0x00507F00
template<class T> void Core::VectorClear(bool release) {
 std::vector<T>& v = *(std::vector<T>*)this;
 if (release) { v.erase(v.begin(), v.end()); std::vector<T> tmp; tmp.swap(v); }
 else if (!v.empty()) { v.resize(0); }
}
template void Core::VectorClear<Math::Vector4f>(bool);

