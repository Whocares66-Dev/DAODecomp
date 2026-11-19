// Candidate for 0x007A1BD0 CCObject::AddApproachRangedSubAction.

void* operator new(unsigned int size);
void operator delete(void* p);

class CDataArrays {
public:
    int pad[8];
    CDataArrays();
    void SetFlag(int index, int value);
    void SetFloat(int index, float value);
    void SetObject(int index, unsigned int value);
};

class CCObject;

class OwnerBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* vf10();
};

class CCObject : public OwnerBase {
public:
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
    static int __stdcall AddApproachRangedSubAction(void* owner, unsigned int targetId, int flag1, float f0, float f1, int unused, int front);
};

// FUNCTION: 0x007A1BD0
int __stdcall CCObject::AddApproachRangedSubAction(void* owner, unsigned int targetId, int flag1, float f0, float f1, int unused, int front)
{
    CCObject* self = ((OwnerBase*)owner)->vf10();
    if (self != 0) {
        CDataArrays* arr = new CDataArrays();
        arr->SetFlag(1, flag1);
        arr->SetFloat(0, f0);
        arr->SetFloat(1, f1);
        arr->SetObject(0, targetId);
        self->AddSubAction(0xf, (int)arr, front, 0, 0);
        return 1;
    }
    return 0;
}
