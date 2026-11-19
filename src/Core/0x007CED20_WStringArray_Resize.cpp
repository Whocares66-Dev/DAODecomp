namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
    void operator=(const wstring& other);
};
}

void* operator_new(unsigned int size);
void operator_delete(void* p);
void __stdcall __ehvec_ctor(void* ptr, unsigned int size, int count, void (__thiscall *ctor)(void *), void (__thiscall *dtor)(void *));
void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (__thiscall *dtor)(void *));

class WStringArray {
public:
    std::wstring* items;
    int count;
    void Clear();
    void Resize(unsigned int count);
};

// FUNCTION: 0x007CED20
void WStringArray::Resize(unsigned int count)
{
    if (count > 0) {
        std::wstring* newItems = new std::wstring[count];
        unsigned int n = this->count;
        if (count < n) {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i) {
            newItems[i] = this->items[i];
        }
        if (this->items) {
            delete[] this->items;
        }
        this->count = count;
        this->items = newItems;
    } else {
        Clear();
    }
}
