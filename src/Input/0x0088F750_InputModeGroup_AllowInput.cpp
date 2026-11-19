// Candidate for 0x0088F750 InputModeGroup::AllowInput.

namespace std {
template <class K, class V>
class map {
public:
    unsigned* find(unsigned* outIterator, const K* key);
    void FUN_00842950(void* a, unsigned* b);
    void* head;
    unsigned size;
};
}

void __cdecl _invalid_parameter_noinfo();

class InputModeGroup {
public:
    char pad0[4];
    std::map<int, void*> items;
    void AllowInput(unsigned int* input);
};

// FUNCTION: 0x0088F750
void InputModeGroup::AllowInput(unsigned int* input)
{
    unsigned iVar1 = items.size;
    unsigned buf[5];
    unsigned* puVar2 = items.find(buf, (const int*)input);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&items)
    {
        _invalid_parameter_noinfo();
    }
    if (puVar2[1] == iVar1)
    {
        buf[0] = *input;
        ((unsigned char*)buf)[4] = 1;
        items.FUN_00842950(&buf[2], buf);
    }
}
