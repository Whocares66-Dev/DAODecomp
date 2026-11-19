class CDataArrays {
public:
    int pad[8];
    CDataArrays();
    void SetInteger(int key, int value);
    void SetFloat(int key, float value);
    void SetString(int key, void* value);
};

class CCObject {
public:
    int pad0[0x62];
    unsigned char visibilityState;
    unsigned char visibilityTarget;
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
    int QueuePlayAnimation(void* block, int a2, int a3, int a4);
};

// FUNCTION: 0x0073D150
int CCObject::QueuePlayAnimation(void* block, int a2, int a3, int a4)
{
    CDataArrays* p = new CDataArrays();
    p->SetInteger(0, *(int*)block);
    p->SetInteger(7, *(int*)((char*)block + 4));
    p->SetInteger(1, *(int*)((char*)block + 8));
    p->SetFloat(3, *(float*)((char*)block + 0xc));
    p->SetString(0, (char*)block + 0x10);
    QueueNewCommand(0xe, (int)p, a2, a3, 0, a4, 1);
    return 1;
}
