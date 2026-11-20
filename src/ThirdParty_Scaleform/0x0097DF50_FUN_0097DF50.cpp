class GFxCharacter {
public:
    char* vfunction3();
};

class GFxASCharacter : public GFxCharacter {
public:
    char* FUN_0097DC20();
    char* vfunction3();
};

// Forwards to the character implementation when the specialized lookup fails.
// FUNCTION: 0x0097DF50
char* GFxASCharacter::vfunction3()
{
    char* result = FUN_0097DC20();
    if (result)
        return result + 8;
    return GFxCharacter::vfunction3();
}
