namespace std {
class wstring {
public:
    wstring(const wstring& source);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

void* FUN_004C08D0(void* table, int key);

class ScriptVariableNames {
public:
    static ScriptVariableNames s_instance;
};

class ScriptVariableKey {
public:
    void* table;
    int mode;
    void* GetName(std::wstring* outWString);
};

// FUNCTION: 0x00702930
void* ScriptVariableKey::GetName(std::wstring* outWString)
{
    int m = this->mode;
    void* t = this->table;
    volatile int tmp = 0;
    void* p = FUN_004C08D0(t != 0 ? t : &ScriptVariableNames::s_instance, m);
    void* src = ((Stub*)p)->GetAddress_0xC();
    outWString->std::wstring::wstring(*(std::wstring*)src);
    return outWString;
}
