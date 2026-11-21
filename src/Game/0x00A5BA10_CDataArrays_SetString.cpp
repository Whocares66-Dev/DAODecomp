namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    void operator=(const wstring& other);
    int pad[7];
};

template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    vector(unsigned int count);
    void resize(unsigned int n);

};
}

class Core { public: template<class T> T* VectorAtOrEmpty(unsigned int index); };
void* operator_new(unsigned int size);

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
    std::vector<std::wstring>* strings;
    int unk18;
    int unk1C;
    void SetString(unsigned int index, const std::wstring* value);
};

// FUNCTION: 0x00A5BA10
void CDataArrays::SetString(unsigned int index, const std::wstring* value)
{
    if (strings == 0) {
        strings = new std::vector<std::wstring>(0);
    }
    if (strings != 0) {
        if (index >= (strings->first ? (unsigned int)(((int)strings->last - (int)strings->first) / 0x1c) : 0)) {
            strings->resize(index + 1);
        }
        ((Core*)strings)->VectorAtOrEmpty<std::wstring>(index)->operator=(*value);
    }
}

