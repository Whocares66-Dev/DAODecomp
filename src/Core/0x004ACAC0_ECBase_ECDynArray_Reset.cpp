namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};

template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
};

template<class T> class ECDynArray {
public:
    void* operator=(void* other);
    static void __cdecl Reset(int first, void* vec);
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x004ACAC0
void __cdecl ECBase::ECDynArray<ECBase::ECString>::Reset(int first, void* vec)
{
    ((ECBase::ECDynArray<ECBase::ECString>*)vec)->operator=(&std::vector<std::wstring>(0));
}
