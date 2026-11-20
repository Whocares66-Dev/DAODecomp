#include <vector>
struct Elem12 { int d[3]; };
class Core {
public:
    std::vector<Elem12> values;
    template<class T> void VectorReserveIfLarger(unsigned int n);
};
// FUNCTION: 0x00571DA0
template<class T> void Core::VectorReserveIfLarger(unsigned int n) {
    if (n > values.size()) values.reserve(n);
}
template void Core::VectorReserveIfLarger<Elem12>(unsigned int);
