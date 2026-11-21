#include <vector>
namespace D3DDriver {
class D3DUmbraRenderer {
public:
    struct DebugLine {
        int data[8];
        float x, y, z, w;
        DebugLine() : x(0.0), y(0.0), z(0.0), w(0.0) {}
        ~DebugLine() {}
        DebugLine(const DebugLine& other) : x(other.x), y(other.y), z(other.z), w(other.w) {
            for (int i = 0; i < 8; ++i) data[i] = other.data[i];
        }
    };
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
// FUNCTION: 0x00878340
template<class T> ECDynArray<T>::ECDynArray(unsigned int n) {
    if (n > 0) this->resize(n, T());
}
template ECDynArray<D3DDriver::D3DUmbraRenderer::DebugLine>::ECDynArray(unsigned int);
}
