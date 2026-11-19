namespace GraphicsStructures {
class CrustHookMap {
public:
    int pad0[0x14 / 4];
    void* followedObject;
};

class Object {
public:
    void SetCrustFollowedObject(void* target);
private:
    int pad0[0x274 / 4];
    CrustHookMap* crustMap;
};
}

// FUNCTION: 0x00543D70
void GraphicsStructures::Object::SetCrustFollowedObject(void* target)
{
    if (crustMap != 0 && target != 0)
        crustMap->followedObject = target;
}
