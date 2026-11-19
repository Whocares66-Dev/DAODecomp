// Candidate for 0x007CECE0 WStringArray::Clear.

namespace std {
class wstring {
public:
    int pad0[7];
    ~wstring();
};
}

void* operator new[](unsigned int size);
void operator delete[](void* p);

class WStringArray {
public:
    std::wstring* items;
    int count;
    void Clear();
};

// FUNCTION: 0x007CECE0
void WStringArray::Clear()
{
    if (this->items) {
        delete[] this->items;
    }
    this->items = 0;
    this->count = 0;
}
