namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
class vector {
public:
    T* first; T* last; T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace Graphics {
class MaterialState {
public:
    void IsValid();
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int pad[2];
    SynchSafePointer(void* p);
    SynchSafePointer(int n);
    void* GetDword_0x0();
    void IsValidState();
    void* Assign(void* target);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

namespace Graphics {
class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
    Multithreading::SynchSafePointer<int> synch;
    std::vector<std::wstring> lists;
    int pad18;
    unsigned char flag1C;
    unsigned char pad1D[3];
    void* deviceHandle;
    Multithreading::SynchSafePointer<int> TakeResult();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
};
}

// FUNCTION: 0x0050EFB0
Multithreading::SynchSafePointer<int> Graphics::MaterialStateBuilderXML2::TakeResult()
{
    if (flag1C == 0)
        return Multithreading::SynchSafePointer<int>(0);  // int ctor
    if (synch.pad[0] != 0) {
        Graphics::MaterialState* s = (Graphics::MaterialState*)synch.GetDword_0x0();
        s->IsValid();
    }
    Multithreading::SynchSafePointer<int> local(&synch);
    synch.Assign(0);
    flag1C = 0;
    return Multithreading::SynchSafePointer<int>(&local);
}
