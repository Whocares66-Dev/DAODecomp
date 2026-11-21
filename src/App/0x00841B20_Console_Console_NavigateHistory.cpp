extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacityEnd;

    unsigned int size() const;
    __forceinline bool empty() const {
        return (first == 0 ? 0 : last - first) == 0;
    }
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int unk1C;
    ECString* Assign(const wchar_t* value);
};
}

class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned int index);
};

namespace Console {
class Console {
public:
    int pad0[0xBC / 4];
    std::vector<std::wstring> history;
    int padCC[(0xEC - 0xCC) / 4];
    unsigned char unkEC, unkED, unkEE, unkEF;
    int unkF0, unkF4;
    ECBase::ECString unkF8;

    void NavigateHistory(bool previous);
};
}

// FUNCTION: 0x00841B20
void Console::Console::NavigateHistory(bool previous)
{
    if (history.empty() || unkEE == 1 || unkEC == 0) {
        _ReadWriteBarrier();
        return;
    }

    if (previous == true) {
        --unkF4;
        if (unkF4 < 0)
            unkF4 = 0;
    } else {
        ++unkF4;
        int index = unkF4;
        if (index >= static_cast<int>(history.size())) {
            unkF4 = history.size();
            unkF8.Assign(L"");
            _ReadWriteBarrier();
            return;
        }
    }

    std::wstring* entry = reinterpret_cast<Core*>(&history)->VectorAtOrEmpty<std::wstring>(unkF4);
    unkF8.text = *entry;
}

