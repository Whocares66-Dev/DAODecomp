
class NxActor;
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    T *m_first;
    T *m_last;
    T *m_end;
    static T s_default;
    __forceinline unsigned int size() const
    {
        return m_first == 0 ? 0 : (unsigned int)(m_last - m_first);
    }
    __forceinline T &at(unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return *(m_first + i);
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (i < size())
            return at(i);
        return s_default;
    }
};
} // namespace ECBase

namespace Physics
{
class PhysicsActor
{
  public:
    NxActor *GetNxActor(unsigned int index);
    int pad0[4];
    ECBase::ECDynArray<NxActor *> actors;
};
} // namespace Physics

struct ActorRef;

namespace Physics
{
unsigned int __cdecl GetActorObjectId(ActorRef *p);

namespace PhysicsScene
{

struct SweepHitSource
{
    virtual void vf0();
    virtual ActorRef *GetActor();
};

template <class T> class PhysicsEntityReport
{
  public:
    unsigned int GetObjectId(unsigned int h0, unsigned int h1, unsigned int h2, unsigned int h3, unsigned int h4,
                             unsigned int h5, unsigned int h6, unsigned int h7, unsigned int h8, unsigned int h9,
                             unsigned int h10, unsigned int h11);
};

} // namespace PhysicsScene
} // namespace Physics

namespace Physics
{

template <class T> class VariableSetPool
{
  public:
    static void *Allocate();
};

class PhysicsNxActorVariableSet
{
  public:
    PhysicsNxActorVariableSet() : unk4(0), unk14(false), unk15(false)
    {
    }
    virtual ~PhysicsNxActorVariableSet()
    {
    }
    int unk4;
    char pad8[0xc];
    bool unk14;
    bool unk15;
};

} // namespace Physics

// From src/Physics/0x0081E920_Physics_PhysicsActor_GetNxActor.cpp
// FUNCTION: 0x0081E920
NxActor *Physics::PhysicsActor::GetNxActor(unsigned int index)
{
    if (actors.size() > index)
        return actors[index];
    return 0;
}

// From
// src/Physics/0x00820FE0_Physics_PhysicsScene_PhysicsEntityReport_GetObjectId.cpp
// FUNCTION: 0x00820FE0
template <>
unsigned int Physics::PhysicsScene::PhysicsEntityReport<int>::GetObjectId(
    unsigned int h0, unsigned int h1, unsigned int h2, unsigned int h3, unsigned int h4, unsigned int h5,
    unsigned int h6, unsigned int h7, unsigned int h8, unsigned int h9, unsigned int h10, unsigned int h11)
{
    ActorRef *a = ((Physics::PhysicsScene::SweepHitSource *)h1)->GetActor();
    return Physics::GetActorObjectId(a);
}

// From
// src/Physics/0x0082C070_Physics_PhysicsNxActorVariableSet_PhysicsNxActorVariableSet.cpp
// FUNCTION: 0x0082C070
Physics::PhysicsNxActorVariableSet *Physics_PhysicsNxActorVariableSet_Create()
{
    Physics::PhysicsNxActorVariableSet *p =
        (Physics::PhysicsNxActorVariableSet *)Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet>::Allocate();
    if (p != 0)
    {
        p->Physics::PhysicsNxActorVariableSet::PhysicsNxActorVariableSet();
    }
    return p;
}
