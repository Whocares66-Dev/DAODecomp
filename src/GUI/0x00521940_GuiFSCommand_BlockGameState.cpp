namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(unsigned short ch, unsigned pos);
    wstring substr(unsigned pos, unsigned count);
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

namespace Input {
class InputNameTable {
public:
    InputNameTable();
    ~InputNameTable();
    char pad[0x58];
    static void* Get();
    int GetId(void* name);
};
}

class InputModeGroup {
public:
    void BarInput(unsigned int* input);
};

class InputModes {
public:
    static void* Get();
    void* Group(void* name);
};

class GuiFSCommand {
public:
    static void BlockGameState(int unused, const char* text);
};

// FUNCTION: 0x00521940
void GuiFSCommand::BlockGameState(int unused, const char* text)
{
    std::wstring local64(text);
    unsigned pos = local64.find(0x20, 0);
    std::wstring local2c = local64.substr(0, pos);
    std::wstring local48 = local64.substr(pos + 1, 0xffffffff);
    unsigned input = ((Input::InputNameTable*)Input::InputNameTable::Get())->GetId(&local48);
    ((InputModeGroup*)((InputModes*)InputModes::Get())->Group(&local2c))->BarInput(&input);
}
