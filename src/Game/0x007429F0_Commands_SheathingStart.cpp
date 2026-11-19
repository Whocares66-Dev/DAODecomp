class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays();
    CDataArrays(const CDataArrays& other);
    int GetInteger(unsigned int index);
    void SetInteger(unsigned int index, int value);
};

class CCObject {
public:
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

struct SheathCommand {
    int unk0;
    CDataArrays* arr;
};

void* operator_new(unsigned int size);

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int SheathingStart(void* command, void* object);
};

// FUNCTION: 0x007429F0
int Commands::SheathingStart(void* command, void* object)
{
    CDataArrays* a = new CDataArrays();
    int v = ((SheathCommand*)command)->arr->GetInteger(1);
    a->SetInteger(0, v);
    ((CCObject*)object)->AddSubAction(0x24, (int)a, 0, 0, 0);
    CDataArrays* b = new CDataArrays(*(CDataArrays*)(command = ((SheathCommand*)command)->arr));
    ((CCObject*)object)->AddSubAction(0x30, (int)b, 0, 1, 0);
    return 1;
}
