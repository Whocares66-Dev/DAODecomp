#pragma once

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
wstring& operator=(const wstring& other);
};
}

namespace stdext { template<class K, class V> struct hash_map { V& operator[](const K& key); }; }

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    int unk4[3];
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
};
}

namespace GraphicsStructures {
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~MorphPartXMLBuilder();  // slot 0, 0x00587E10
    virtual void ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap);  // override slot 1, matched, 0x00589C70
    MorphPartXMLBuilder();
    std::wstring morphName;  // +0x10 own, 1 files; also: ? morphName (own, 2 files)
};
}

