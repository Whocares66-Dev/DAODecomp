#include "D3DDriver/D3DUmbraRenderer.h"

// Construction policy for the renderer's line storage: only the color is
// initialized; copying preserves the two endpoints as well.
struct LineValue {
    D3DDriver::Vec4 from, to, color;
    LineValue() { color.x = 0.0f; color.y = 0.0f; color.z = 0.0f; color.w = 0.0f; }
    ~LineValue() {}
    LineValue(const LineValue& other) {
        color.x = other.color.x; color.y = other.color.y; color.z = other.color.z; color.w = other.color.w;
        for (int i = 0; i < 8; ++i)
            reinterpret_cast<int*>(this)[i] = reinterpret_cast<const int*>(&other)[i];
    }
};
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
// FUNCTION: 0x00878340
template<class T> ECDynArray<T>::ECDynArray(unsigned int n) {
    if (n > 0) this->resize(n, T());
}
template ECDynArray<LineValue>::ECDynArray(unsigned int);
}


