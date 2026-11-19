// Candidate for 0x0088EC00 InputModeGroup::AllowsInput.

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
    char pad0[4];
    std::map<int, void*> items;
    bool AllowsInput(int* key);
};

// FUNCTION: 0x0088EC00
bool InputModeGroup::AllowsInput(int* key)
{
    unsigned iVar1 = items.size;
    unsigned it[2];
    unsigned* puVar2 = items.find(it, key);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&items)
    {
        _invalid_parameter_noinfo();
    }
    return puVar2[1] != iVar1;
}
