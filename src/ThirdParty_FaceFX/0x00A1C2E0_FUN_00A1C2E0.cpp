struct FxName {
    void FUN_00A0F520(const char*, int, int);
};
struct FxCompiledFaceGraph {
    int unk0;
    int unk4;
    int unk8;
    void Initialize(const char*, int, int);
    void* Build(void*);
    void Store(void*);
};

// FUNCTION: 0x00A1C2E0
void* FUN_00A1C2E0(FxName* param_1, FxCompiledFaceGraph* param_2) {
    param_1->FUN_00A0F520("FxCompiledFaceGraph", 1, 0);
    void* value = param_2->Build(param_1);
    ((FxCompiledFaceGraph*)((char*)param_2 + 0xc))->Store(value);
    return param_1;
}
