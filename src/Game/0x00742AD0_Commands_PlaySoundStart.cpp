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
    int PlaySoundStart(CCommand* command, CCObject* object);
};

// FUNCTION: 0x00742AD0
int Commands::PlaySoundStart(CCommand* command, CCObject* object)
{
    if (object != 0) {
        CDataArrays* b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x26, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}
