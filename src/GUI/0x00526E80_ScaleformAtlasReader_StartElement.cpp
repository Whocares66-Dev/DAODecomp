#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
};

template<class T>
class vector {
public:
    int pad;
    T* first; T* last; T* end;
    ~vector();
    void push_back(const T& value);
};

class ios_base {
public:
    ~ios_base();
};

template<class C, class T, class A>
class basic_stringstream : public ios_base {
public:
    basic_stringstream();
    int pad[0x88 / 4];
};

template<class C, class T>
class basic_istream {
public:
    void* operator>>(float& value);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
};
}

class StringMap {
public:
    void* FindOrDefault(void* key);
};

class WideStringStream {
public:
    void* ResetWideStringStream(std::wstring s);
};

struct Range5 {
    int idx;
    float a, b, c, d;
};

class ScaleformAtlasMap {
public:
    bool Insert(const std::wstring& name, const Range5& record);
};

class ScaleformAtlasReader {
public:
    char pad0[0x34];
    ScaleformAtlasMap* atlasTable;
    std::vector<std::wstring>* textureNames;
    void StartElement(void* elementName, void* attributes);
};

// FUNCTION: 0x00526E80
void ScaleformAtlasReader::StartElement(void* elementName, void* attributes)
{
    if (((ECBase::ECString*)elementName)->operator==((unsigned short*)L"AtlasTexture")) {
        std::wstring key(L"Name");
        void* v = ((StringMap*)attributes)->FindOrDefault(&key);
        textureNames->push_back(*(std::wstring*)v);
    }
    else if (((ECBase::ECString*)elementName)->operator==((unsigned short*)L"SourceTexture")) {
        std::basic_stringstream<wchar_t, int, int> ss;
        {
            std::wstring key(L"OffsetAndScale");
            void* v = ((StringMap*)attributes)->FindOrDefault(&key);
            ((WideStringStream*)&ss)->ResetWideStringStream(*(std::wstring*)v);
        }
        Range5 rec;
        rec.a = 0.0f; rec.b = 0.0f; rec.idx = -1; rec.c = 0.0f; rec.d = 0.0f;
        std::wstring* first = textureNames->first;
        int n = first == 0 ? 0 : (int)(textureNames->last - first);
        rec.idx = n - 1;
        std::basic_istream<wchar_t, int>* is = (std::basic_istream<wchar_t, int>*)&ss;
        is->operator>>(rec.a);
        is->operator>>(rec.b);
        is->operator>>(rec.c);
        is->operator>>(rec.d);
        {
            std::wstring key(L"Name");
            atlasTable->Insert(*(std::wstring*)((StringMap*)attributes)->FindOrDefault(&key), rec);
        }
    }
}
