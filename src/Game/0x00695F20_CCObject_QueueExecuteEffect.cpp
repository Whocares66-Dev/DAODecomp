// Candidate for 0x00695F20 CCObject::QueueExecuteEffect.

class CDataArrays {
public:
    int pad[8];
    CDataArrays();
    void SetInteger(int key, int value);
    void SetObject(int key, int value);
};

class Stub {
public:
    int GetDword_0x34();
};

class CGameEffect {
public:
    int pad0[0xA];
    int durationType;     // +0x28
    int pad1[5];
    int creatorId;        // +0x40
    int GetAnimationPriority();
};

class CCObject {
public:
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
    void QueueExecuteEffect(CGameEffect* param_1);
};

// FUNCTION: 0x00695F20
void CCObject::QueueExecuteEffect(CGameEffect* param_1)
{
    CDataArrays* arr = new CDataArrays();
    if (param_1->durationType == 1) {
        int v = reinterpret_cast<Stub*>(param_1)->GetDword_0x34();
        arr->SetInteger(1, v);
        v = param_1->GetAnimationPriority();
        arr->SetInteger(2, v);
        arr->SetObject(1, param_1->creatorId);
    }
    QueueNewCommand(0x20, (int)arr, 1, 1, 0, -1, 1);
}
