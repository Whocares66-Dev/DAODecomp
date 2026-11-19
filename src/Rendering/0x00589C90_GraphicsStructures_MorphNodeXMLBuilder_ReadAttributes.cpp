// Candidate for 0x00589C90 GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace stdext {
template <class K, class V>
struct hash_map {
    V& operator[](const K& key);
};
}

extern std::wstring g_morphNameAttribute;

namespace GraphicsStructures {
class MorphNodeXMLBuilder {
public:
    char pad0[0x34];
    std::wstring morphName;
    void ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap);
};
}

// FUNCTION: 0x00589C90
void GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap)
{
    morphName = (*attributeMap)[g_morphNameAttribute];
}
