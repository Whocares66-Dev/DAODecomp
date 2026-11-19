namespace GraphicsStructures {

class Dependency {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
};

namespace Core {
template <class T>
class VectorBase {
public:
    void VectorRemoveValue(const T& value);
};
}

class Object {
public:
    void RemoveDependent(Dependency* dependency);
private:
    int pad0[0x264 / 4];
    Core::VectorBase<Dependency*> dependents;
};

}

// FUNCTION: 0x0054A2B0
void GraphicsStructures::Object::RemoveDependent(Dependency* dependency)
{
    dependency->vf20();
    dependents.VectorRemoveValue(dependency);
}
