namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t ch, unsigned off);
    wstring substr(unsigned off, unsigned count);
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
    static void* Get();
    int GetId(void* name);
};
}

class InputModeGroup {
public:
    void AllowInput(unsigned int* input);
};

class InputModes {
public:
    static void* Get();
    void* Group(void* name);
};

class GuiFSCommand {
public:
    static void EnableGameState(int unused, const char* text);
};

// FUNCTION: 0x00521840
void GuiFSCommand::EnableGameState(int unused, const char* text)
{
    std::wstring name(text);
    unsigned idx = name.find(0x20, 0);
    std::wstring group = name.substr(0, idx);
    std::wstring action = name.substr(idx + 1, 0xffffffff);
    unsigned int id = ((Input::InputNameTable*)Input::InputNameTable::Get())->GetId(&action);
    ((InputModeGroup*)((InputModes*)InputModes::Get())->Group(&group))->AllowInput(&id);
}
