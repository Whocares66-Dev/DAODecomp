namespace Multithreading {
template <class T> struct SynchSafePointer {
    int pad[3];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace std {
template <class T> struct vector {
    int pad[6];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template <class T> struct ECDynArray {
    int pad[7];
    void DeleteAll(bool deleteElements);
    ~ECDynArray() { DeleteAll(false); reinterpret_cast<std::vector<T>*>(this)->_Tidy(); }
};
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct EmptyDtor {
    int x;
    ~EmptyDtor() { _ReadWriteBarrier(); }
};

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
class MaterialBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual void TakeResult();
    virtual ~MaterialBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);

    Multithreading::SynchSafePointer<int> ptr4;
    std::vector<void*> vec10;
    EmptyDtor mid;
    ECBase::ECDynArray<void*> dyn2C;
};
}

// FUNCTION: 0x0050C740
Graphics::MaterialBuilderXML2::~MaterialBuilderXML2()
{
}
