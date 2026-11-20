struct ScaleformObject {
    int pad0[5];
    void FUN_0094C290(int first, int second);
    int pad14[30];
    unsigned char unk8C;
    unsigned char unk8D;
    void FUN_009DB7B0(float first, float second);
};

// FUNCTION: 0x009DB7B0
void ScaleformObject::FUN_009DB7B0(float first, float second) {
    int secondInt = (int)second;
    int firstInt = (int)first;
    ScaleformObject* subobject = (ScaleformObject*)((char*)this + 0x14);
    subobject->FUN_0094C290(firstInt, secondInt);
    unk8D = 0;
}
