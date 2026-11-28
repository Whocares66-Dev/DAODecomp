#pragma once

#include "Stub.h"
class SemanticTable;
class MaterialObjectRef
{
  public:
    void *GetName();
    void GetShaderPointer();
    void CallShaderSlot3();
    bool SelectSemantic(void *name);
    void CallShaderSlot4();
    void *FindSemantic(void *name);
    void *FindMaterialById(int id);
    bool IsValid() const;
    int unk0;
    union {
        Stub inner;
        Stub shader;
        int unk4;
    };
    int unk8;
    void *unkResult;
};
