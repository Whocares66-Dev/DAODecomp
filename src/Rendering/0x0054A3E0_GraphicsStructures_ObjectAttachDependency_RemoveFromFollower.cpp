namespace GraphicsStructures {
class Object {
public:
    void RemoveDependency(void* dependency);
};

class ObjectAttachDependency {
public:
    char pad0[0x2c];
    Object* child;
    void RemoveFromFollower();
};
}

// FUNCTION: 0x0054A3E0
void GraphicsStructures::ObjectAttachDependency::RemoveFromFollower()
{
    if (child != 0) {
        child->RemoveDependency(this);
    }
}
