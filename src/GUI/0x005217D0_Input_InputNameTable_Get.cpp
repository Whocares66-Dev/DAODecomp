namespace Input {
class InputNameTable {
public:
    InputNameTable();
    ~InputNameTable();
    char pad[0x58];
    static void* Get();
};
}

// FUNCTION: 0x005217D0
void* Input::InputNameTable::Get()
{
    static InputNameTable s_instance;
    return &s_instance;
}
