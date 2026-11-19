namespace ECBase {
template <class T>
class ECDynArray {
public:
    void* data;
    int count;
    int capacity;
    int pad;
    void VectorRemoveValue(T* value);
};
}

namespace GraphicsStructures {
class Dependency {
public:
    virtual ~Dependency();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
};

class Object {
public:
    void RemoveDependency(void* dependency);
private:
    int pad0[0x1f8 / 4];
    ECBase::ECDynArray<void*> dependencies;
};
}

// FUNCTION: 0x0054A280
void GraphicsStructures::Object::RemoveDependency(void* dependency)
{
    static_cast<GraphicsStructures::Dependency*>(dependency)->vf20();
    dependencies.VectorRemoveValue(&dependency);
}
