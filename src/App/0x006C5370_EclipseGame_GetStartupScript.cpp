namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
};
}

class EclipseGame {
public:
    void* GetStartupScript(void* out);
private:
    char pad0[0x128];
};

// FUNCTION: 0x006C5370
void* EclipseGame::GetStartupScript(void* out)
{
    volatile int state = 0;
    std::wstring* s = (std::wstring*)out;
    s->wstring_copy(&pad0[0x128]);
    return out;
}
