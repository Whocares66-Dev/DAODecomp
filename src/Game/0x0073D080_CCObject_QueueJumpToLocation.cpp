// Candidate for 0x0073D080 CCObject::QueueJumpToLocation.

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetVector(int index, void* v);
    void SetFlag(int index, int flag);
    void SetObject(int index, int obj);
};

class CCObject {
public:
    int pad0[0x4C];
    int orientation[4];
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
    int QueueJumpToLocation(void* position, int area, int flag, int a4, int a5);
};

// FUNCTION: 0x0073D080
int CCObject::QueueJumpToLocation(void* position, int area, int flag, int a4, int a5)
{
    CDataArrays* p = new CDataArrays();
    p->SetVector(0, position);
    p->SetVector(1, orientation);
    p->SetFlag(0, flag);
    p->SetObject(0, area);
    QueueNewCommand(10, (int)p, a4, a5, 0, -1, 1);
    return 1;
}
