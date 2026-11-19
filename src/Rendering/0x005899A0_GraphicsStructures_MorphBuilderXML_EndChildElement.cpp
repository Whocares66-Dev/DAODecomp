extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace std {
class wstring {
public:
    int pad[7];
};
template<class T> class vector {
public:
    void push_back(void* value);
};
}

class StringList {
public:
    bool Contains(void* str);
};

namespace GraphicsStructures {
namespace Morph {
class NodeInfo {
public:
    void CopyFields_0x04_0x20(const void* other);
};
}
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    bool count(void* key);
    V* operator[](void* key);
};
}

class ChildNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18();
};

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int pad0[3];
};
}

namespace GraphicsStructures {
class MorphBuilderXML : public XMLParser3000::XMLNodeBuilder {
public:
    MorphBuilderXML(void* owner);
    virtual void* TakeMorph();
    virtual ~MorphBuilderXML();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    char* unk10;
    void* owner;
    int unk18;
};
}

// FUNCTION: 0x005899A0
bool GraphicsStructures::MorphBuilderXML::EndChildElement(const wchar_t* name, void* child, bool* done)
{
    if (_wcsicmp(name, L"Morph") == 0) {
        *done = false;
        if (unk18 == 1) {
            unk18 = 2;
            return true;
        }
    } else {
        if (_wcsicmp(name, L"Part") == 0) {
            *done = true;
            char* c = (char*)child;
            if (*(int*)(c + 0x24) == 0 || !((StringList*)(unk10 + 0x90))->Contains(c + 0x10)) {
                ((std::vector<std::wstring>*)(unk10 + 0x90))->push_back(c + 0x10);
            }
            return true;
        }
        if (_wcsicmp(name, L"TintFile") == 0) {
            *done = true;
            ((std::vector<std::wstring>*)(unk10 + 0xa0))->push_back((char*)child + 0x10);
            return true;
        }
        if (_wcsicmp(name, L"MeshHierarchy") == 0) {
            *done = true;
            char* c = (char*)child;
            if (*(c + 0x64) != 0) {
                if (!((stdext::hash_map<std::wstring, GraphicsStructures::Morph::NodeInfo>*)(unk10 + 0x24))->count(c + 0x34)) {
                    stdext::hash_map<std::wstring, GraphicsStructures::Morph::NodeInfo>* m = (stdext::hash_map<std::wstring, GraphicsStructures::Morph::NodeInfo>*)(unk10 + 0x24);
                    GraphicsStructures::Morph::NodeInfo* n = m->operator[](c + 0x34);
                    void* other = ((ChildNode*)child)->vf18();
                    n->CopyFields_0x04_0x20(other);
                }
            }
            return true;
        }
    }
    return false;
}
