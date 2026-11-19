// Candidate for 0x007A1D70 CCObject::AddSubAction41.

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetObject(int index, unsigned int value);
    void SetFloat(int index, float value);
    void SetInteger(int index, int value);
};

class CCObject {
public:
    int pad0[0x1];
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
    static int __stdcall AddSubAction41(CCObject* owner, unsigned int targetId, float distance, int value, int front);
};

// FUNCTION: 0x007A1D70
int __stdcall CCObject::AddSubAction41(CCObject* owner, unsigned int targetId, float distance, int value, int front)
{
    if (owner != 0) {
        CDataArrays* p = new CDataArrays();
        p->SetObject(0, targetId);
        p->SetFloat(0, distance);
        p->SetInteger(0, value);
        owner->AddSubAction(0x29, (int)p, front, 0, 0);
        return 1;
    }
    return 0;
}
