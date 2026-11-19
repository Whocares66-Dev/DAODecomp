class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays(const CDataArrays& other);
};

class CCObject {
public:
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
    int SpeakStrrefStart(CCommand* command, CCObject* object);
};

// FUNCTION: 0x007428B0
int Commands::SpeakStrrefStart(CCommand* command, CCObject* object)
{
    if (object != 0) {
        CDataArrays* b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x23, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}
