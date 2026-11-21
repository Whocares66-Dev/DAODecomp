class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    CDataArrays(const CDataArrays& other);
    int GetObject(unsigned int index);
    void SetObject(int index, int value);
    void SetFlag(int index, int value);
    void SetFloat(int index, float value);
    void SetInteger(int index, int value);
};

class CSCommandHandler {
public:
    int GetMovementMode(void* creature, unsigned int commandType);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* GetCreature();
    virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual float vf9C();
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class CCommand {
public:
    char pad0[2];
    unsigned char byte2;
    char pad3;
    CDataArrays* data;
};

class Commands {
public:
    int UseObjectStart(CCommand* command, CCObject* object);
    char pad0[0x6c];
    void* target;
};

// FUNCTION: 0x00745920
int Commands::UseObjectStart(CCommand* command, CCObject* object)
{
    if (object != 0) {
        CCObject* creature = object->GetCreature();
        if (creature != 0) {
            float f = object->vf9C();
            int v = command->data->GetObject(0);
            CDataArrays* arr = new CDataArrays();
            arr->SetObject(0, v);
            arr->SetFlag(1, 1);
            arr->SetFlag(2, 1);
            arr->SetFloat(1, 0.0f);
            arr->SetFloat(0, 0.0f);
            arr->SetFloat(3, f);
            int mode = ((CSCommandHandler*)this)->GetMovementMode(creature, command->byte2);
            arr->SetInteger(2, mode);
            creature->AddSubAction(4, (int)arr, 0, 0, 0);
        }
        CDataArrays* copy = new CDataArrays(*(CDataArrays*)(command = (CCommand*)command->data));
        object->AddSubAction(0x15, (int)copy, 0, 0, 0);
        return 1;
    }
    return 0;
}

