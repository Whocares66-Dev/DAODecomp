namespace Console { class ConsoleFunc_; }

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    static T s_default;

    unsigned size() const {
        if (!first) return 0;
        return last - first;
    }

    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline T* At(unsigned i) {
        if (i < this->size()) return &(*this)[i];
        return &std::vector<T>::s_default;
    }
};
}
namespace Console {
class ConsoleFunc_ {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void* GetText();
};

class Console {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12(void* text, int channel, int flag, float seconds);
    int pad0[(0xE0 - 4) / 4];
    ECBase::ECDynArray<ConsoleFunc_*> unkE0;
    int unkEC;
    unsigned unkF0;
    static float s_lineDuration;
    void PrintCompletions();
};
}

// FUNCTION: 0x008413A0
void Console::Console::PrintCompletions()
{
    ConsoleFunc_** begin = unkE0.first;
    unsigned i = 0;
    unsigned n = 5;
    if (unkE0.size() < 5) {
        n = unkE0.size();
        unkF0 = 0;
        if (n <= 0) {
            return;
        }
    }
    do {
        unsigned cnt = unkE0.size();
        unsigned idx = unkF0 % cnt;
        unkF0 = idx;
        vfunction12((*unkE0.At(idx))->GetText(), i + 2, 0, s_lineDuration);
        unkF0 = unkF0 + 1;
        i = i + 1;
    } while (i < n);
}










