#include <vector>
#include <string>

namespace Physics {

class PhysicsActor {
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
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual const std::wstring& vf84();
};

template <class T>
inline T* VecBegin(std::vector<T>& v)
{
    return v.size() != 0 ? &v.front() : 0;
}

template <class T>
inline T* VecEnd(std::vector<T>& v)
{
    return v.size() != 0 ? &v.back() + 1 : 0;
}

class IPhysicsObject {
public:
};

class PhysicsObject : public IPhysicsObject {
public:
    virtual ~PhysicsObject();
    int scene;
    std::vector<PhysicsActor*> actors;
    int unk18;
    void* cloths[4];
    void* owner;
    unsigned int GetActorNames(std::vector<std::wstring>* names);
};

}

// FUNCTION: 0x00839FC0
unsigned int Physics::PhysicsObject::GetActorNames(std::vector<std::wstring>* names)
{
    for (PhysicsActor** it = VecBegin(actors); it != VecEnd(actors); ++it)
        names->push_back((*it)->vf84());
    return names->size();
}
