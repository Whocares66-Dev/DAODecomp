#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace NXU
{
class C_RigidBody;
class C_PhysicsModel
{
  public:
    C_RigidBody *locateRigidBody(const char *);
};
class C_Base
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual C_Base *vf4(const char *);
    char pad[0x1c];
    NxMat34 transform;
};
class C_RigidBody
{
  public:
    void getActor(void *, C_Base *, NxMat34 *, void *, void *);
};
class C_InstanceRigidBody
{
  public:
    char pad[0x18];
    const char *rigidBody;
    const char *node;
    int unk20[3];
    int unk2C[3];
    void getActors(void *, C_Base *, C_PhysicsModel *, const NxMat34 *);
};
} // namespace NXU
__forceinline NxVec3 rotate(const NxMat33 &m, NxVec3 v)
{
    NxVec3 dst;
    dst.x = m(0, 0) * v.x + m(0, 1) * v.y + m(0, 2) * v.z;
    dst.y = m(1, 0) * v.x + m(1, 1) * v.y + m(1, 2) * v.z;
    dst.z = m(2, 0) * v.x + m(2, 1) * v.y + m(2, 2) * v.z;
    return dst;
}
// FUNCTION: 0x008D4870
void NXU::C_InstanceRigidBody::getActors(void *a, C_Base *scene, C_PhysicsModel *model, const NxMat34 *parent)
{
    if (model)
    {
        C_RigidBody *body = model->locateRigidBody(rigidBody);
        if (body)
        {
            NxMat34 transform(false);
            transform.id();
            if (node)
            {
                C_Base *found = scene->vf4(node);
                if (found)
                {
                    transform = found->transform;
                    transform.t = parent->t + rotate(parent->M, transform.t);
                    transform.M.multiply(parent->M, transform.M);
                }
            }
            body->getActor(a, scene, &transform, unk2C, unk20);
        }
    }
}
