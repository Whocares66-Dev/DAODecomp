class CCObject;

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays(const CDataArrays& other);
    void SetInteger(int a, int b);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* GetCreature();
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class CSCommandHandler {
public:
    int GetMovementMode(void* creature, unsigned int commandType);
};

class CCommandRec {
public:
    char pad0[2];
    unsigned char byte2;
    CDataArrays* arr4;
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int DriveStart(void* command, void* object);
};

// FUNCTION: 0x00745870
int Commands::DriveStart(void* command, void* object)
{
    CCObject* obj = ((CCObject*)object)->GetCreature();
    CDataArrays* arr = 0;
    if (obj != 0) {
        CCommandRec* cmd = (CCommandRec*)command;
        arr = new CDataArrays(*cmd->arr4);
        unsigned int type = cmd->byte2;
        int mode = ((CSCommandHandler*)this)->GetMovementMode(obj, type);
        arr->SetInteger(2, mode);
        obj->AddSubAction(0x10, (int)arr, 0, 0, 0);
    }
    return 1;
}
