class InputModeGroup;
class InputModes { public: static InputModes* __cdecl Get(); InputModeGroup* Group(void* name); };
class InputModeGroup { public: void AllowInput(unsigned int* input); };
class Input { public: static void __cdecl AllowInputModes(unsigned int* input, void* name, unsigned int count); };
// FUNCTION: 0x006DC8C0
void __cdecl Input::AllowInputModes(unsigned int* input, void* name, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        InputModes::Get()->Group(name)->AllowInput(input);
        name = (char*)name + 0x1c;
    }
}
