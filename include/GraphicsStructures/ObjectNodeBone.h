#pragma once
// GraphicsStructures::ObjectNodeBone, 0x200 bytes (GetMemoryFootprint
// 0x005B5D00 adds 0x200): an ObjectNode with its inverse bind matrix (+0x180,
// UpdateBindPose 0x005B5DB0) and its skinning matrix (+0x1C0,
// UpdateWorldTransform 0x005B5D40).
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>

namespace GraphicsStructures
{
class ObjectNodeBoneBlueprint;
class ObjectNodeBone : public ObjectNode
{
  public:
    virtual int GetKind();
    virtual void UpdateWorldTransform(void *, void *, void *); // 0x005B5D40
    virtual void UpdateBindPose(void *);                       // 0x005B5DB0
    virtual void GetMemoryFootprint(int *, int *);             // 0x005B5D00
    __forceinline ObjectNodeBone(Object *owner, ObjectNodeBlueprint *blueprint) : ObjectNode(owner, blueprint)
    {
    }
    // The out-of-line constructor 0x005B0920 takes `this` on the stack with its
    // arguments and permits null (a custom convention; caller pops 12 bytes):
    // declared variadic so callers pass it so.
    ObjectNodeBone(Object *owner, ObjectNodeBoneBlueprint *blueprint, ...) throw();
    // ObjectNodeBone.cpp writes the same function as a static, until the
    // whole-program build.
    static void *ConstructAt(void *where, void *owner,
                             void *blueprint); // 0x005B0920
    Math::Matrix4x4f bindInverse;              // +0x180
    Math::Matrix4x4f skinMatrix;               // +0x1C0 (the model-space matrix times bindInverse)
};
typedef char ObjectNodeBone_size_check[sizeof(ObjectNodeBone) == 0x200 ? 1 : -1];

// The bone's blueprint: its bone index at +0x130 (Instantiate 0x005B09A0
// registers the node under it).
class ObjectNodeBoneBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsBone()
    {
        return true;
    } // slot 13: the class test (folded return true 0x004137C0)
    virtual ObjectNodeBlueprint *GetBoneBlueprint()
    {
        return this;
    } // slot 28: the class cast (folded return this 0x0079AF30)
    virtual unsigned GetNodeSize()
    {
        return sizeof(ObjectNodeBone);
    } // slot 3: the node's size (0x0095E9F0, folded: mov eax, 0x200)
    virtual ~ObjectNodeBoneBlueprint()
    {
    } // Scalar deleting destructor at 0x0058C020.
    virtual void GetMemoryFootprint(int *a, int *b); // 0x005B08E0
    virtual ObjectNode *Instantiate(char **cursor, void *context, Object *owner, Object *crustTarget,
                                    ObjectBlueprint *objectBlueprint,
                                    int *readerWord); // 0x005B09A0
    int boneIndex;                                    // +0x130
    // inline in ModelHierarchyReader::ReadBoneBlueprint 0x00595610: no bone yet
    ObjectNodeBoneBlueprint() : boneIndex(-1)
    {
    }
};
} // namespace GraphicsStructures
