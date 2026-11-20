namespace Math { struct Vector4f { float x,y,z,w; }; }
namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    int pad1;
    unsigned size() const { return first == 0 ? 0 : last-first; }
    void resize(unsigned);
};
}
extern std::vector<Math::Vector4f> g_lightStateVec4Array13, g_lightStateVec4Array14;
namespace Renderer {
class LightState {
public:
    int pad0[0x210/4];
    int lightsStamp, layoutStamp, frameStamp;
    bool useOwnerBounds;
    LightState();
    void* LightState_Complete();
};
}
class OwnerGuard {
public:
    Renderer::LightState* owner;
    __forceinline OwnerGuard(Renderer::LightState* p) : owner(p) {
        p->LightState::LightState();
        p->lightsStamp = 0;
        p->layoutStamp = 0;
        p->frameStamp = 0;
        p->useOwnerBounds = false;
    }
    __forceinline ~OwnerGuard() { owner = 0; }
};
// FUNCTION: 0x0046C440
void* Renderer::LightState::LightState_Complete() {
    OwnerGuard guard(this);
    if (g_lightStateVec4Array13.size() != 13) g_lightStateVec4Array13.resize(13);
    if (g_lightStateVec4Array14.size() != 14) g_lightStateVec4Array14.resize(14);
    return this;
}
