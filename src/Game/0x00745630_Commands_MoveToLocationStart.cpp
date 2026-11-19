class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    CDataArrays(CDataArrays* other);
    int GetInteger(unsigned int index);
    void SetInteger(unsigned int index, int value);
    void* GetVector(unsigned int index);
    void SetVector(unsigned int index, void* value);
    int GetFlag(unsigned int index);
};

class CCCreature;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* GetCreature();
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
    char pad4[0x421 - 4];
    unsigned char flag421;
};

class CCommand {
public:
    char pad0[2];
    unsigned char movementByte;
    char pad3;
    CDataArrays* data;
};

class CSCommandHandler {
public:
    int GetMovementMode(void* creature, int commandType);
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int MoveToLocationStart(CCommand* command, CCObject* object);
};

// FUNCTION: 0x00745630
int Commands::MoveToLocationStart(CCommand* command, CCObject* object)
{
    CCObject* self = object->GetCreature();
    CDataArrays* arr = 0;
    if (self != 0) {
        CDataArrays* a = new CDataArrays();
        arr = a;
        int v = command->data->GetInteger(0);
        a->SetInteger(0, v);
        self->AddSubAction(0x24, (int)a, 0, 0, 0);

        CDataArrays* b = new CDataArrays(command->data);
        unsigned int mt = command->movementByte;
        int mode = ((CSCommandHandler*)this)->GetMovementMode(self, mt);
        b->SetInteger(2, mode);
        self->AddSubAction(0x0e, (int)b, 0, 0, 0);

        CDataArrays* c = new CDataArrays();
        void* vec = command->data->GetVector(1);
        c->SetVector(0, vec);
        self->AddSubAction(0x2a, (int)c, 0, 0, 0);

        if (command->data->GetFlag(10) != 0) {
            self->flag421 = 1;
        }
    }
    return 1;
}
