class Conversation {
public:
    char pad0[0x20];
    void * GetLineText(void* out, unsigned int line);
    void * GetLineLocString(void* out, unsigned int line);
};

// FUNCTION: 0x007F00F0
void * Conversation::GetLineLocString(void* out, unsigned int line)
{
    volatile int x = 0;
    reinterpret_cast<Conversation*>(reinterpret_cast<char*>(this) + 0x20)->GetLineText(out, line);
    return out;
}
