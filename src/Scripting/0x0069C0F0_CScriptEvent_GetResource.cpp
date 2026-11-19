namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    void operator=(const wstring& other);
    int pad[7];
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void* GetOrDefault(unsigned int index);
    int unk0;
    T* begin;
    T* end;
};
}

class CScriptEvent {
public:
    void* GetResource(unsigned int index);
    int pad0[0x12];
    ECBase::ECDynArray<std::wstring>* resourceNames;
};

// FUNCTION: 0x0069C0F0
void* CScriptEvent::GetResource(unsigned int index)
{
    ECBase::ECDynArray<std::wstring>* arr = resourceNames;
    if (arr && arr->begin) {
        int count = arr->end - arr->begin;
        if (index < (unsigned int)count)
            return arr->GetOrDefault(index);
    }
    static std::wstring s_emptyString;
    return &s_emptyString;
}
