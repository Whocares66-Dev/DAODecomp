// Candidate for 0x00589C70 GraphicsStructures::MorphPartXMLBuilder::ReadAttributes.

namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    V& operator[](const K& key);
};
}

extern std::wstring g_morphNameAttribute;

namespace GraphicsStructures {
class MorphPartXMLBuilder {
public:
    char pad0[0x10];
    std::wstring morphName;
    void ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap);
};
}

// FUNCTION: 0x00589C70
void GraphicsStructures::MorphPartXMLBuilder::ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap)
{
    morphName = (*attributeMap)[g_morphNameAttribute];
}
