#include <algorithm>
namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
 T* ptr; unsigned char weak;
 SafePointer(const SafePointer&);
 SafePointer& operator=(const SafePointer&);
 void Reset();
 ~SafePointer() { Reset(); }
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;
// FUNCTION: 0x00462BA0 std::_Rotate
void (*force_it)(LightRef*, LightRef*, LightRef*, int*, LightRef*) = &std::_Rotate<LightRef*, int, LightRef>;
