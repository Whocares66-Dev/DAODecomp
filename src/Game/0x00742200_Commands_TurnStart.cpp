void* __cdecl operator_new(unsigned int size);
inline void* operator new(unsigned int size) { return operator_new(size); }

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays(const CDataArrays& other);
};

class CCObject {
public:
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

struct CCommand {
    int unk0;
    CDataArrays* data;
    CDataArrays& Get() { return *data; }
};

class Commands {
public:
    int TurnStart(CCommand* command, CCObject* object);
};

// FUNCTION: 0x00742200
int Commands::TurnStart(CCommand* command, CCObject* object)
{
    CDataArrays* p = new CDataArrays(command->Get());
    object->AddSubAction(0x2a, (int)p, 0, 0, 0);
    return 1;
}
