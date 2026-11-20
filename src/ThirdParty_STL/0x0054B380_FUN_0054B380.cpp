struct Core {
    template<class T>
    int VectorIndexOf(T* value);
};

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
struct vector : public Core {
    int unk0;
    T* first;
    T* last;
    void push_back(void* val);
};
}

namespace ECResMan {
class TypeList : public std::vector<std::wstring> {
public:
    unsigned int AddUnique(void* type);
};
}

// FUNCTION: 0x0054B380
unsigned int ECResMan::TypeList::AddUnique(void* type)
{
    unsigned int idx = this->VectorIndexOf<std::wstring>((std::wstring*)type);
    if (idx != (unsigned int)-1) {
        return idx;
    }
    unsigned int r;
    if (this->first == 0) {
        r = 0;
    } else {
        r = this->last - this->first;
    }
    this->push_back(type);
    return r;
}
