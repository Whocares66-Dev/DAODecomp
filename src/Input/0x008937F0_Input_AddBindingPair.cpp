class Input {
public:
    static Input* __stdcall Get(int* key1, int* key2, int input);
    int AppendBindingPair();
    static void __stdcall AddBindingPair(int* key1, int* key2, int input);
};

// FUNCTION: 0x008937F0
void __stdcall Input::AddBindingPair(int* key1, int* key2, int input)
{
    Get(key1, key2, input)->AppendBindingPair();
}
