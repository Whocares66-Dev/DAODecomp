#include <new>
namespace Renderer {
class LightState { public: LightState(); };
class LightStatePool { public: LightState* Acquire(); LightState* AcquireConstructed(); };
}
// FUNCTION: 0x00579480
Renderer::LightState* Renderer::LightStatePool::AcquireConstructed() {
    LightState* p = Acquire();
    if (p) new (p) LightState;
    return p;
}
