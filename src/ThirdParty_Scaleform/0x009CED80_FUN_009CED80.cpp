struct GMatrix2D { void SetIdentity(); };
// FUNCTION: 0x009CED80
void* __fastcall FUN_009CED80(void* self, void*) {
    int* words = (int*)self;
    words[2] = 0;
    words[3] = 0;
    ((GMatrix2D*)((char*)self + 0x10))->SetIdentity();
    *(unsigned char*)self = 0;
    *((unsigned char*)self + 1) = 2;
    words[1] = 0;
    return self;
}
