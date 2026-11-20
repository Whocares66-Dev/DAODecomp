struct Receiver { void* FUN_009804B0(int zero); };
struct Result { void* object; float value; int unk08; int unk0C; unsigned char unk10; Result* Init(int** param_1); };
// FUNCTION: 0x00964DC0
Result* Result::Init(int** param_1) {
    int* q = *param_1;
    Receiver* receiver = (Receiver*)((char*)q + 0x10);
    void* p = ((Receiver*)((char*)receiver + 0x22c))->FUN_009804B0(0);
    object=p; *(int*)((char*)p+0xc)+=1; value=0.0f; unk08=0; unk0C=0; unk10=0; return this;
}
