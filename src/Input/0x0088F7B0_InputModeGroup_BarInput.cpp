namespace std {
template <class K, class V>
class map {
public:
    unsigned* find(unsigned* outIterator, const K* key);
    void FUN_00842950(unsigned* out, const K* key);
    void* head;
};
}

void __cdecl _invalid_parameter_noinfo();

class InputModeGroup {
public:
    char pad0[0x18];
    std::map<int, void*> barred;
    int barredCount;
    void BarInput(unsigned int* input);
};

// FUNCTION: 0x0088F7B0
void InputModeGroup::BarInput(unsigned int* input)
{
    int iVar1 = barredCount;
    struct { int key; unsigned char flag; } kf;
    unsigned* puVar2 = barred.find((unsigned*)&kf, (const int*)input);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&barred)
    {
        _invalid_parameter_noinfo();
    }
    if ((int)puVar2[1] == iVar1)
    {
        unsigned out[3];
        kf.key = *(int*)input;
        kf.flag = 1;
        barred.FUN_00842950(out, &kf.key);
    }
}
