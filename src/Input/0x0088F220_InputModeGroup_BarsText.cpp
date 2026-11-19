namespace std {
class wstring {
public:
    int pad[7];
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
    bool allowAllText;
    char pad0[0x5b];
    std::map<std::wstring, void*> barredText;
    bool AllowsText(const std::wstring& text);
    int BarsText(const std::wstring& text);
};

// FUNCTION: 0x0088F220
int InputModeGroup::BarsText(const std::wstring& text)
{
    if (!allowAllText || AllowsText(text))
    {
        std::map<std::wstring, void*>* m = &barredText;
        unsigned iVar1 = m->size;
        unsigned it[2];
        unsigned* puVar2 = m->find(it, &text);
        if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)m)
        {
            _invalid_parameter_noinfo();
        }
        if (puVar2[1] == iVar1)
        {
            return 0;
        }
    }
    return 1;
}
