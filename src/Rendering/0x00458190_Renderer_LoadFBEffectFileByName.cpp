namespace std {
class wstring {
public:
    int unk0, unk4, unk8;
    wchar_t buf[8];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};
}

extern int g_emptyString;

class Renderer {
public:
    static void __cdecl ProcessFBEffectRequests();
    static void __cdecl QueueFBEffectRequest(void* owner, void* file, void* effect);
    static void __cdecl LoadFBEffectFileByName(void* fileName);
};

// FUNCTION: 0x00458190
void __cdecl Renderer::LoadFBEffectFileByName(void* fileName)
{
    bool isDefault = ((ECBase::ECString*)fileName)->operator==((void*)&g_emptyString);
    std::wstring copy(isDefault ? (const std::wstring&)std::wstring(L"da_init") : *(const std::wstring*)fileName);
    Renderer::QueueFBEffectRequest(0, &copy, &copy);
    Renderer::ProcessFBEffectRequests();
}
