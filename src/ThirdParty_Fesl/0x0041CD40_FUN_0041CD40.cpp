struct FeslResultState { int pad[0x105]; int result; };
struct FeslObject {
    int unk0;
    FeslResultState* unk4;
    int unk8;
    void FUN_00436B80(void* value);
    void FUN_00436AE0(void* value);
    int FUN_0041CD40(FeslObject* arg);
};

// Copies two fields into the supplied Fesl object and returns its result state.
// FUNCTION: 0x0041CD40
int FeslObject::FUN_0041CD40(FeslObject* arg) {
    arg->FUN_00436B80((char*)this + 4);
    arg->FUN_00436AE0((char*)this + 8);
    return arg->unk4->result;
}
