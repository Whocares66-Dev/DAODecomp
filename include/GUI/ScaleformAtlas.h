#pragma once
namespace std {
class wstring { public: void* _Myproxy; union { wchar_t _Buf[8]; wchar_t* _Ptr; } _Bx; unsigned int _Mysize, _Myres; wstring(); ~wstring(); wstring& operator=(const wstring&); };
template<class T> class vector { public: int pad0[4]; vector(unsigned int count = 0); void _Tidy(); ~vector() { _Tidy(); } T* VectorAtOrEmpty(unsigned int); };
template<class T> class list { public: int unk0; void* listHead; void clear(); };
}
struct AtlasEntry { int index; float u0,v0,u1,v1; };
struct AtlasInfo { std::wstring texture; float u0,v0,u1,v1; };
template<class V> class StringMap { public: int pad0[0x16]; V* FindOrDefault(std::wstring*); };
struct Pair { void* first; void* second; };
class HashTable { public: void FUN_00519860(int, Pair*); };
namespace ECBase { template<class T> class ECDynArray { public: void Clear(bool); }; }
namespace GUI {
struct AtlasEntry;
struct AtlasKey { int index; float x,y,w,h; AtlasKey(int i,float a,float b,float c,float d):index(i),x(a),y(b),w(c),h(d) {} };
template<class K,class V> class DefaultHashMap : public StringMap< ::AtlasEntry> { public: DefaultHashMap(AtlasKey); ~DefaultHashMap(); };
class ScaleformAtlas {
public:
    DefaultHashMap<std::wstring, AtlasEntry> entries;
    std::vector<std::wstring> textureNames;
    bool LoadAtlasFile(void*); int* GetTextureNames(); AtlasInfo Find(std::wstring*); ~ScaleformAtlas(); ScaleformAtlas(); void Clear();
};
}

