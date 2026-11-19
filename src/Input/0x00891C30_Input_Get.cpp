void* __cdecl operator_new(unsigned int size);

class Input {
public:
    Input();
    static Input* Get();
    bool IsDown(int* key);
    float FloatValue(int* key);
    int unk0[0x4c / 4];
};

Input* g_input;

// FUNCTION: 0x00891C30
Input* Input::Get()
{
    if (g_input == 0) {
        g_input = new Input();
    }
    return g_input;
}
