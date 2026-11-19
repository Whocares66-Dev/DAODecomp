namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template <class K, class V>
class map {
public:
    unsigned* find(unsigned* outIterator, const K* key);
    void* head;
    unsigned size;
};
}

void __cdecl _invalid_parameter_noinfo();

class InputModeGroup {
public:
    char pad0[0x2c];
    bool allowAllText;
    char pad1[3];
    std::map<std::wstring, void*> barredText;
    int AllowsText(const std::wstring& text);
};

// FUNCTION: 0x0088F1D0
int InputModeGroup::AllowsText(const std::wstring& text)
{
    if (!allowAllText)
    {
        int iVar1 = barredText.size;
        unsigned it[2];
        unsigned* puVar2 = barredText.find(it, &text);
        if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&barredText)
        {
            _invalid_parameter_noinfo();
        }
        if ((int)puVar2[1] == iVar1)
        {
            return false;
        }
    }
    return true;
}
