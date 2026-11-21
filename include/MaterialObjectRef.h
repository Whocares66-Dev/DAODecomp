#pragma once

class SemanticTable;
class Stub {
public:
    int unk0;
    Stub* GetDword_0x0();
    void* GetAddress_0x1C();
    Stub* GetAddress_0x8();
    SemanticTable* Get();
};

class MaterialObjectRef {
public:
    void* GetName();
    void GetShaderPointer();
    void CallShaderSlot3();
    bool SelectSemantic(void* name);
    void CallShaderSlot4();
    void* FindSemantic(void* name);
    void* FindMaterialById(int id);
    bool IsValid() const;
    int unk0;
    union { Stub inner; Stub shader; int unk4; };
    int unk8;
    void* unkResult;
};
