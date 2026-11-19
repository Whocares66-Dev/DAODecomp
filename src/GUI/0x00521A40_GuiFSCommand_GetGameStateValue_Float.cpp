namespace std {
struct wstring {
    wstring(const char* text);
    ~wstring();
    int unk0[7];
};
}

namespace Input {
class InputNameTable {
public:
    static InputNameTable* Get();
    int GetId(std::wstring* name);
};
class Input {
public:
    float FloatValue() const;
};
Input* __stdcall Get(int* id);
}

class GuiMovie {
public:
    void SetFSCommandReturnValue(void* value);
};

struct FSCommandValue {
    int unk0;
    int unk4;
    double value;
};

class GuiFSCommand {
public:
    static void GetGameStateValue_Float(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x00521A40
void GuiFSCommand::GetGameStateValue_Float(GuiMovie* movie, const char* name)
{
    int id;
    {
        std::wstring wname(name);
        id = Input::InputNameTable::Get()->GetId(&wname);
    }
    float f = Input::Get(&id)->FloatValue();
    FSCommandValue ret;
    ret.unk0 = 3;
    ret.value = (double)f;
    movie->SetFSCommandReturnValue(&ret);
}
