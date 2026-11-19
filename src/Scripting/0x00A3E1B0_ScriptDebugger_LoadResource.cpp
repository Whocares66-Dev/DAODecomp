namespace std {
    class wstring {
    public:
        char pad[28];
        wstring(const wchar_t* s);
        ~wstring();
        void* append(const void* right);
    };
}

class Resources {
public:
    int raw;
    ~Resources();
    void* Data();
    int Size();
    void Release();
    Resources& operator=(const Resources& other);
    static Resources Find(const std::wstring& name, int type);
};

extern int DAT_00AF046C;

class ScriptDebugger {
public:
    int LoadResource(void* name, void* outData, void* outSize, void* owner);
};

// FUNCTION: 0x00A3E1B0
int ScriptDebugger::LoadResource(void* name, void* outData, void* outSize, void* owner)
{
    const wchar_t* s;
    if (*(unsigned*)((char*)name + 0x18) >= 8) {
        s = *(const wchar_t**)((char*)name + 4);
    } else {
        s = (const wchar_t*)((char*)name + 4);
    }
    std::wstring local2c(s);
    if (owner != 0) {
        local2c.append((char*)owner + 0x20);
    }
    *(Resources*)this = Resources::Find(local2c, DAT_00AF046C);
    if (*(int*)this == 0) {
        return -603;
    }
    *(void**)outData = ((Resources*)this)->Data();
    *(int*)outSize = ((Resources*)this)->Size();
    return 0;
}
