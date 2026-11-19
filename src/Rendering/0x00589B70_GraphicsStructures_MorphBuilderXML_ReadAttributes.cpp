#include <stddef.h>

void* operator_new(unsigned int size);
void* operator new(unsigned int size);
void operator delete(void* p);

namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
    unsigned int find(const wchar_t* s, unsigned int pos);
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    V& operator[](const K& key);
};
}

namespace ECBase {
struct ECString {
    std::wstring Left(unsigned int count);
};
}

extern std::wstring g_morphNameAttribute;
extern const wchar_t g_morphBuilderMorExtension[];

namespace GraphicsStructures {
class Morph {
public:
    int pad[0x180 / 4];
    Morph(void* manager, int mostDerived);
};

class MorphBuilderXML {
public:
    int pad0[4];
    void* unk10;
    void* owner;
    void* unk18;
    void ReadAttributes(void* attributeMap);
};
}

// FUNCTION: 0x00589B70
void GraphicsStructures::MorphBuilderXML::ReadAttributes(void* attributeMap)
{
    unk10 = new GraphicsStructures::Morph(owner, 1);
    if (unk10 == 0) {
        unk18 = (void*)3;
        return;
    }
    std::wstring* name = &((stdext::hash_map<std::wstring, std::wstring>*)attributeMap)->operator[](g_morphNameAttribute);
    ((std::wstring*)((char*)unk10 + 8))->operator=(*name);
    unsigned int pos = ((std::wstring*)((char*)unk10 + 8))->find(g_morphBuilderMorExtension, 0);
    if (pos != 0xffffffff) {
        ((std::wstring*)((char*)unk10 + 8))->operator=(((ECBase::ECString*)((char*)unk10 + 8))->Left(pos));
    }
}
