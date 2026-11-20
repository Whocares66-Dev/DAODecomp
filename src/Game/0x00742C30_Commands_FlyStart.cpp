class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays(const CDataArrays& other);
};

class CCObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void* vf10();
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class CCommand {
public:
    int unk0;
    CDataArrays* data;
};

__forceinline CDataArrays* CommandData(CCommand* c)
{
    return c->data;
}

class Commands {
public:
    int FlyStart(CCommand* command, CCObject* object);
};

// FUNCTION: 0x00742C30
int Commands::FlyStart(CCommand* command, CCObject* object)
{
    if (object->vf10() != 0) {
        CDataArrays* b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x2f, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}
