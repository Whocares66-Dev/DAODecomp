// Candidate for 0x007A1E70 CSSubActionHandler::WaitForAnimationLength.

class CDataArrays {
public:
    int GetFlag(int index);
    unsigned short GetInteger(int index);
    void SetFlag(int index, int value);
};

class CCObject {
public:
    int AnimationLength(int id);
};

struct SubAction {
    int pad0[3];
    int field0C;
    int field10;
    int field14;
    int pad18;
    CDataArrays *arrays;
};

class CSSubActionHandler {
public:
    int pad0;
    int WaitForAnimationLength(void *subAction, void *owner);
};

// FUNCTION: 0x007A1E70
int CSSubActionHandler::WaitForAnimationLength(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CCObject *obj = (CCObject *)owner;
    int flag = sa->arrays->GetFlag(0);
    unsigned short id = sa->arrays->GetInteger(0);
    if (flag == 0) {
        sa->arrays->SetFlag(flag, 1);
        sa->field14 = obj->AnimationLength(id);
        return 0;
    }
    return (sa->field14 - sa->field0C) <= 0;
}
