// Candidate for 0x0069EE80 CCCreature::QueueStartConversation.

class CDataArrays {
public:
    int pad0[0x20 / 4];
    CDataArrays();
    void SetObject(int index, int value);
    void SetString(int index, int str);
};

class CCObject {
public:
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
};

class CCCreature : public CCObject {
public:
    int pad0[0x10 / 4];
    int QueueStartConversation(int targetId, void* name, int a, int b);
};

// FUNCTION: 0x0069EE80
int CCCreature::QueueStartConversation(int targetId, void* name, int a, int b)
{
    CDataArrays* arr = new CDataArrays();
    arr->SetObject(0, targetId);
    arr->SetString(0, b);
    QueueNewCommand(0x12, (int)arr, (int)name, a, 0, -1, 1);
    return 1;
}
