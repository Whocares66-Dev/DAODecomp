namespace Core {
template <class T>
struct Vector {
    T* data;
    int count;
    int cap;
};
template <class T>
struct Ref {
    T* p;
};
template <class T>
int __fastcall VectorIndexOf(Vector<T>* v, Ref<T> value);
}

namespace Physics {
class PhysicsActor {
public:
    void ReleaseNxActor(unsigned int actor);
    void ReleaseNxActorAt(unsigned int index);
private:
    int pad0[3];
public:
    Core::Vector<unsigned int> nxActors;
};
}

// FUNCTION: 0x0081ED60
void Physics::PhysicsActor::ReleaseNxActor(unsigned int actor) {
    Core::Ref<unsigned int> r = { &actor };
    int index = Core::VectorIndexOf(&nxActors, r);
    if (index >= 0) {
        ReleaseNxActorAt(index);
    }
}
