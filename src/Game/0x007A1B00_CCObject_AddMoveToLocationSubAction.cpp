class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetFlag(int index, unsigned char flag);
    void SetFloat(int index, float value);
    void SetVector(int index, void* position);
};

class CCObject {
public:
    int pad0[0x62];
    static int __stdcall AddMoveToLocationSubAction(void* object, void* position, unsigned char flag, float value, int a, int b);
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

// FUNCTION: 0x007A1B00
int __stdcall CCObject::AddMoveToLocationSubAction(void* object, void* position, unsigned char flag, float value, int a, int b)
{
    if (object != 0) {
        CDataArrays* p = new CDataArrays();
        p->SetFlag(1, flag);
        p->SetFloat(0, value);
        p->SetVector(0, position);
        ((CCObject*)object)->AddSubAction(0xe, (int)p, b, 0, 0);
        return 1;
    }
    return 0;
}
