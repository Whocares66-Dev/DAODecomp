class InputMapper {
public:
    static InputMapper* Get();
    void AddEntry(unsigned int* key, unsigned int* state, void* text, unsigned char* flag);
};

class Input {
public:
    static void __stdcall AddMapperEntry(unsigned int* key, unsigned int* state, void* text, unsigned char* flag);
};

// FUNCTION: 0x00892820
void __stdcall Input::AddMapperEntry(unsigned int* key, unsigned int* state, void* text, unsigned char* flag)
{
    InputMapper::Get()->AddEntry(key, state, text, flag);
}
