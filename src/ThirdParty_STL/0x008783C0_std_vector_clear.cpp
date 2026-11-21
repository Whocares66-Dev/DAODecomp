#include <vector>
namespace D3DDriver { namespace D3DUmbraRenderer {
struct DebugLine {
    int data[8];
    float x, y, z, w;
    DebugLine() : x(0), y(0), z(0), w(0) {}
    ~DebugLine() {}
    DebugLine(const DebugLine& o) : x(o.x), y(o.y), z(o.z), w(o.w) { for (int i=0; i<8; ++i) data[i]=o.data[i]; }
};
}}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
    __forceinline void resize(unsigned n) { std::vector<T>::resize(n, T()); }
};
}
// FUNCTION: 0x008783C0
template<class T> void ECBase::ECDynArray<T>::Clear(bool release)
{
    if (release) {
        this->clear();
        std::vector<T> tmp;
        tmp.swap(*this);
        return;
    }
    if (!this->empty()) this->resize(0);
}
template void ECBase::ECDynArray<D3DDriver::D3DUmbraRenderer::DebugLine>::Clear(bool);




