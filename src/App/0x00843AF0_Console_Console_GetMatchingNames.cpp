extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class vector {
public:
    int allocator;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    void push_back(const T& value);
    static T s_default;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline T* At(unsigned i) {
        if (i < this->size()) return &(*this)[i];
        return &std::vector<T>::s_default;
    }
    void Clear(bool release);
};
}

namespace Console {
class ConsoleFunc {
public:
    virtual void* ExecuteNoArguments() = 0;
    virtual void* Execute(void* args) = 0;
    virtual ~ConsoleFunc();
    virtual const std::wstring& vf0C();
};

class Console {
public:
    int pad0[0xcc / 4];
    ECBase::ECDynArray<std::wstring> unkCC;
    ECBase::ECDynArray<ConsoleFunc*> unkDC;
    void FindMatchingFunctions(void* prefix);
    void* GetMatchingNames(void* prefix);
};
}

// FUNCTION: 0x00843AF0
void* Console::Console::GetMatchingNames(void* prefix)
{
    Console* self = this;
    int count;
    FindMatchingFunctions(prefix);
    unkCC.Clear(false);
    count = self->unkDC.size();
    for (unsigned i = 0; (int)i < count; ++i) {
        ConsoleFunc** p = self->unkDC.At(i);
        const std::wstring& value = (*p)->vf0C();
        unkCC.push_back(value);
    }
    return &unkCC;
}
