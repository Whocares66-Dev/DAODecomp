namespace std {
struct wstring {
    void* wstring_copy(void* source);
};
}

class EclipseGame {
public:
    int pad0[0x234 / 4];
    void* unk234;
    void* GetLocaleOverride(void* result);
};

// FUNCTION: 0x005DD800
void* EclipseGame::GetLocaleOverride(void* result)
{
    volatile int tmp = 0;
    reinterpret_cast<std::wstring*>(result)->wstring_copy(&unk234);
    return result;
}
