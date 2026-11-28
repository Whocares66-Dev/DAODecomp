#include "AnimBase.h"

class AnimModelBase
{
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
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void SetLodLevel(int *morph, bool high);
};
namespace GraphicsStructures
{
class Object
{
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
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual int *GetMorphSafePointer();
    int unk4;
    AnimModelBase model;
    void TakeOverFrom(Object *source, bool a, bool b);
};
} // namespace GraphicsStructures
class VfxManager
{
  public:
    static VfxManager *Get();
    void MoveAttachedEffects(GraphicsStructures::Object *, GraphicsStructures::Object *);
};
class AnimModelLods
{
  public:
    AnimBase *owner;
    AnimModelBase *currentModel;
    AnimModelBase *pendingModel;
    char padC[0xa8];
    int ownerLodLevel;
    void ReleaseCurrentModel(bool recycle);
    void FUN_00A67CF0(unsigned level);
    void FUN_00A686E0(unsigned level, int role, int flag);
    bool ActivatePendingModel(int mode, int level);
};
// FUNCTION: 0x00A68910
bool AnimModelLods::ActivatePendingModel(int mode, int level)
{
    AnimModelBase *pending = pendingModel;
    bool hadPending = pending != 0;
    if ((mode == 0 || mode == 1) && pending != 0 && currentModel != 0)
    {
        GraphicsStructures::Object *pendingObj = (GraphicsStructures::Object *)((char *)pending - 8);
        GraphicsStructures::Object *sourceObject = (GraphicsStructures::Object *)((char *)currentModel - 8);
        bool m = mode == 1;
        if (m && *sourceObject->GetMorphSafePointer() != 0 && *pendingObj->GetMorphSafePointer() == 0)
        {
            bool big = level > 1;
            pendingObj->model.SetLodLevel(sourceObject->GetMorphSafePointer(), big);
        }
        pendingObj->TakeOverFrom(sourceObject, m, m);
        VfxManager::Get()->MoveAttachedEffects(sourceObject, pendingObj);
    }
    ReleaseCurrentModel(mode == 1);
    currentModel = pendingModel;
    ownerLodLevel = level;
    pendingModel = 0;
    owner->OnModelActivated(mode);
    if (mode == 0)
    {
        for (unsigned i = 0; i < 4; ++i)
        {
            FUN_00A67CF0(i);
            FUN_00A686E0(i, 0, 1);
            if (owner->IsLodRequested(i))
                FUN_00A686E0(i, 1, 1);
        }
    }
    return hadPending;
}
