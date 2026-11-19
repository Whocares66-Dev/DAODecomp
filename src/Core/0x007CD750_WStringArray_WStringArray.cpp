namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
};
}

void* operator_new(unsigned int size);
void __stdcall __ehvec_ctor(void* ptr, unsigned int size, int count, void (__thiscall *ctor)(void *), void (__thiscall *dtor)(void *));

class WStringArray {
public:
    std::wstring* items;
    int count;
    WStringArray(unsigned int count);
};

// FUNCTION: 0x007CD750
WStringArray::WStringArray(unsigned int count)
{
    this->items = 0;
    this->count = count;
    if (count > 0) {
        this->items = new std::wstring[count];
    }
}
