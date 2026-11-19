namespace std {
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
    char pad0[1];
    bool flag1;
    char pad1[0x16];
    std::map<int, void*> barred;
    bool AllowsInput(int* key);
    int BarsInput(int* key);
};

// FUNCTION: 0x0088EC40
int InputModeGroup::BarsInput(int* key)
{
    if (!flag1 || AllowsInput(key))
    {
        std::map<int, void*>* m = &barred;
        unsigned iVar1 = m->size;
        unsigned it[2];
        unsigned* puVar2 = m->find(it, key);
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
