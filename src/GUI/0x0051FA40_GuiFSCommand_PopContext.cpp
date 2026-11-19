namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};

template <class T>
class vector {
public:
    T* back();
    int pad[4];
};
}

class InputModes {
public:
    static void* Get();
    void Activate(int* slot, void* name);
    void Deactivate(int* slot, void* name);
};

class Core {
public:
    int VectorIndexOf(std::wstring* name);
};

class GuiFSCommand {
public:
    static void PopContext(int unused, const char* text);
    void EraseVectorRange(unsigned int index, int count);
};

extern std::vector<std::wstring> g_guiContextStack;
extern std::wstring* DAT_00c315c0;
extern std::wstring* DAT_00c315c4;

// FUNCTION: 0x0051FA40
void GuiFSCommand::PopContext(int unused, const char* text)
{
    std::wstring name(text);
    int index;
    {
        std::wstring key(text);
        index = ((Core*)&g_guiContextStack)->VectorIndexOf(&key);
    }
    if (index >= 0) {
        int count = (DAT_00c315c0 == 0) ? 0 : (DAT_00c315c4 - DAT_00c315c0);
        ((GuiFSCommand*)&g_guiContextStack)->EraseVectorRange(index, count - index);
        if (DAT_00c315c0 == 0 ||
            (DAT_00c315c4 - DAT_00c315c0) == 0) {
            int flag = 1;
            ((InputModes*)InputModes::Get())->Deactivate(&flag, &name);
        } else {
            int flag = 1;
            void* top = g_guiContextStack.back();
            ((InputModes*)InputModes::Get())->Activate(&flag, top);
        }
    }
}
