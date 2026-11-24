#include "XMLParser2/XMLBuilderBase.h"  // verified class header (tools/adopt.py)
namespace General {
struct SafePointer {
    int pad[2];
    void* Assign(void* target);
};
}

namespace Multithreading {
template<class T> struct SynchSafePointer : public General::SafePointer {
    SynchSafePointer(void* object = 0);
    SynchSafePointer(const SynchSafePointer& other);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace std {
template<class T> struct vector {
    int pad[3];
};
template<> struct vector<void*> {
    int pad[3];
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<void*> {
    ECDynArray(unsigned int count = 0);
    void DeleteAll(bool deleteElements);
};
}

namespace Gff4 {
struct File {
    int pad[43];
    File(unsigned int platform, unsigned int fileType);
    ~File();
};
}

namespace GraphicsStructures {
class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase {
public:
    MeshBuilderXML2(XMLParser2::IXMLParser* parser, void* device);
    Multithreading::SynchSafePointer<int> unk8;
    void* unk10;
    bool unk14;
    int pad18;
    ECBase::ECDynArray<int> unk1C;
    int pad28;
    bool unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    Gff4::File unk44;
    std::vector<void*> unkF0;
    virtual Multithreading::SynchSafePointer<int> TakeResult();
    virtual ~MeshBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
    void DefineMeshTemplates();
};
}

// FUNCTION: 0x00581200
Multithreading::SynchSafePointer<int> GraphicsStructures::MeshBuilderXML2::TakeResult()
{
    if (!unk14)
        return Multithreading::SynchSafePointer<int>(0);
    Multithreading::SynchSafePointer<int> local(unk8);
    unk14 = false;
    unk8.Assign(0);
    return local;
}
