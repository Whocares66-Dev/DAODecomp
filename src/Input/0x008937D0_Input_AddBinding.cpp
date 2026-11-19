class Input {
public:
    static Input* __stdcall Get(int* key, int input);
    int AppendBinding();
    static void __stdcall AddBinding(int* key, int input);
};

// FUNCTION: 0x008937D0
void __stdcall Input::AddBinding(int* key, int input)
{
    Get(key, input)->AppendBinding();
}
