#include <wchar.h>

namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool freeStorage);
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
};
}

namespace GraphicsStructures {
class TransformBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    int pad4[3];
    std::vector<void*> TransformBuilder_data;
    virtual ~TransformBuilder();
    virtual void EndElement(const wchar_t* name);
    void ParseFloatList();
};
}

// FUNCTION: 0x00589AD0
void GraphicsStructures::TransformBuilder::EndElement(const wchar_t* name)
{
    if (_wcsicmp(name, L"Translation") != 0) {
        if (_wcsicmp(name, L"Rotation") != 0) {
            if (_wcsicmp(name, L"Scale") != 0) {
                return;
            }
        }
    }
    ParseFloatList();
}
