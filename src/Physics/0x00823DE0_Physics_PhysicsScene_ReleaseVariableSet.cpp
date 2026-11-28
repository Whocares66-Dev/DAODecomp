class NxMat34;
class NxQuat;
class NxVec3;

namespace Physics
{

template <class T> class PhysicsNxActorVariableSet;
template <class T> class PhysicsNxClothVariableSet;
class PhysicsNxActorVariableSet_Unknown16;

template <class T> class VariableSetPool
{
  public:
    void Release(void **slot);
};

class VariableSet
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18();
    virtual bool vf1C();
    virtual bool vf20();
    virtual bool vf24();
    virtual bool vf28();
};

class PhysicsScene
{
  public:
    static VariableSetPool<PhysicsNxActorVariableSet<NxMat34> > s_nxMat34VariableSetPool;
    static VariableSetPool<PhysicsNxActorVariableSet<NxQuat> > s_nxQuatVariableSetPool;
    static VariableSetPool<PhysicsNxActorVariableSet<NxVec3> > s_nxVec3VariableSetPool;
    static VariableSetPool<PhysicsNxClothVariableSet<float> > s_nxClothFloatVariableSetPool;
    static void __stdcall ReleaseVariableSet(void *variableSet);
};

// FUNCTION: 0x00823DE0
void __stdcall PhysicsScene::ReleaseVariableSet(void *variableSet)
{
    static VariableSetPool<PhysicsNxActorVariableSet_Unknown16> s_nxUnknown16VariableSetPool;
    VariableSet *vs = *(VariableSet *volatile *)&variableSet;
    if (vs->vf20())
    {
        variableSet = vs;
        s_nxMat34VariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf1C())
    {
        variableSet = vs;
        s_nxQuatVariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf18())
    {
        variableSet = vs;
        s_nxVec3VariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf24())
    {
        variableSet = vs;
        s_nxUnknown16VariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf28())
    {
        variableSet = vs;
        s_nxClothFloatVariableSetPool.Release(&variableSet);
    }
}
} // namespace Physics
