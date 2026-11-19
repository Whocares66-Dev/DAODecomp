namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Core {
template<class T>
struct Vector {
    int unk0;
    T* first;
    T* last;
    T* VectorAtOrEmpty(unsigned int index);
};
}

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    Core::Vector<std::wstring>* strings;
    int unk18;
    int unk1C;
    std::wstring* GetString(unsigned int index);
};

// FUNCTION: 0x00A5A2E0
std::wstring* CDataArrays::GetString(unsigned int index)
{
    Core::Vector<std::wstring>* s = strings;
    if (s != 0 && s->first != 0) {
        unsigned int count = (unsigned int)(s->last - s->first);
        if (index < count) {
            return s->VectorAtOrEmpty(index);
        }
    }
    static std::wstring s_emptyString;
    return &s_emptyString;
}
