#pragma once
#include "XMLParser3000/XMLNodeBuilder.h"

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
wstring& operator=(const wstring& other);
};
}

namespace stdext { template<class K, class V> struct hash_map { V& operator[](const K& key); }; }

namespace GraphicsStructures {
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~MorphPartXMLBuilder();  // slot 0, 0x00587E10
    virtual void ReadAttributes(void* attributeMap) {
        ReadAttributes(static_cast<stdext::hash_map<std::wstring, std::wstring>*>(attributeMap));
    }
    void ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap);  // 0x00589C70
    MorphPartXMLBuilder();
    std::wstring morphName;  // +0x10 own, 1 files; also: ? morphName (own, 2 files)
};
}

