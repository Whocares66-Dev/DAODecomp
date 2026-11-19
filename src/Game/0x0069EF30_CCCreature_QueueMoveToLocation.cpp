// Candidate for 0x0069EF30 CCCreature::QueueMoveToLocation.

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetFlag(int flag, int value);
    void SetFloat(int index, float value);
    void SetVector(int index, void* value);
    void SetInteger(int index, int value);
};

class CCObject {
public:
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
};

class CCCreature {
public:
    char pad0[0x120];
    float position[4];
    int QueueMoveToLocation(void* pos, int run, float f, int a, int b, int c, int d, int e, int g, int h, int i);
};

// FUNCTION: 0x0069EF30
int CCCreature::QueueMoveToLocation(void* pos, int run, float f, int a, int b, int c, int d, int e, int g, int h, int i)
{
    CDataArrays* arr = new CDataArrays();
    arr->SetFlag(1, run);
    arr->SetFloat(0, f);
    arr->SetVector(0, pos);
    arr->SetFlag(6, a);
    arr->SetInteger(0, b);
    arr->SetFlag(9, h);
    arr->SetFlag(0xc, i);
    ((CCObject*)this)->QueueNewCommand(0x14, (int)arr, c, d, e, g, 1);
    return 1;
}
