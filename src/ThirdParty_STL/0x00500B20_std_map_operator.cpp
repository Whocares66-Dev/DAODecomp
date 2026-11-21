#include <map>
namespace Math {
struct VectorUA4f {
 float x,y,z,w;
 VectorUA4f() {}

 VectorUA4f(const VectorUA4f&);
};
}
// FUNCTION: 0x00500B20 std::map<unsigned int,Math::VectorUA4f>::operator[]
template class std::map<unsigned int,Math::VectorUA4f>;
