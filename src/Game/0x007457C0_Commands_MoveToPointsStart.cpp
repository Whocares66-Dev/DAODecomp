#include <windows.h>

void* operator new(unsigned int size);

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays(const CDataArrays& other);
    void SetInteger(int a, int b);
};

class CCObject {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual CCObject* unk10();
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class CCommand {
public:
    char pad0[2];
    unsigned char b2;
    CDataArrays* data4;
};

class CSCommandHandler {
public:
    int GetMovementMode(void* creature, unsigned int commandType);
};

class Commands : public CSCommandHandler {
public:
    int MoveToPointsStart(CCommand* command, CCObject* object);
};

// FUNCTION: 0x007457C0
int Commands::MoveToPointsStart(CCommand* command, CCObject* object)
{
    CDataArrays* arr = 0;
    CCObject* o = object->unk10();
    if (o != 0) {
        arr = new CDataArrays(*command->data4);
        unsigned int t = command->b2;
        int mode = GetMovementMode(o, t);
        arr->SetInteger(2, mode);
        o->AddSubAction(0x34, (int)arr, 0, 0, 0);
    }
    return 1;
}
