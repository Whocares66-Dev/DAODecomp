namespace Console {
class Console {
public:
    Console();
    ~Console();
    int pad0[0x144 / 4];
    static void* Get();
};
}

// FUNCTION: 0x008445D0
void* Console::Console::Get()
{
    static ::Console::Console s_instance;
    return &s_instance;
}
