namespace std {
template <class K, class V>
class map {
public:
    unsigned* find(unsigned* outIterator, const K* key);
    void* head;
};
}

void __cdecl _invalid_parameter_noinfo();

class InputModeGroup {
public:
    class TextSet {
    public:
        bool Insert(void* text, unsigned char* flag);
    };
    char pad0[0x30];
    std::map<int, void*> barred;
    int barredCount;
    void Allow(void* text);
};

// FUNCTION: 0x0088F810
void InputModeGroup::Allow(void* text)
{
    int iVar1 = barredCount;
    unsigned it[2];
    unsigned* puVar2 = barred.find(it, (const int*)text);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&barred)
    {
        _invalid_parameter_noinfo();
    }
    if ((int)puVar2[1] == iVar1)
    {
        unsigned char flag = 1;
        ((TextSet*)&barred)->Insert(text, &flag);
    }
}
