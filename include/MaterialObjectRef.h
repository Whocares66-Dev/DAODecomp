#pragma once

#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
class MaterialObject;
}
class SemanticTable;
class MaterialObjectRef
{
  public:
    void *GetName();
    void *GetShaderPointer();
    void CallShaderSlot3();
    bool SelectSemantic(void *name);
    void CallShaderSlot4();
    void *FindSemantic(void *name);
    void *FindMaterialById(int id);
    bool IsValid() const;
    int unk0;
    Multithreading::SynchSafePointer<Graphics::MaterialObject> object; // +4 target, +8 weak byte
    void *unkResult;
};
