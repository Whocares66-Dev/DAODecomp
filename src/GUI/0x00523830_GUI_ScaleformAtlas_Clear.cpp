namespace std {
template<class T> class vector {
public:
    int pad0[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad0[7];
    ~wstring();
};
template<class T> class list {
public:
    int unk0;
    void* listHead;
    void clear();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool release);
};
}

struct Pair { void* first; void* second; };
__forceinline Pair MakePair(void* a, void* b) { Pair p; p.second = b; p.first = a; return p; }
class HashTable {
public:
    void FUN_00519860(int n, Pair* key);
};

namespace GUI {
class ScaleformAtlas {
public:
    int pad0;
    std::list<int> entries;
    int pad1;
    HashTable buckets;
    int pad2[3];
    int mask;
    int maxIndex;
    int pad3[12];
    ECBase::ECDynArray<std::wstring> textureNames;
    void Clear();
};
}

// FUNCTION: 0x00523830
void GUI::ScaleformAtlas::Clear()
{

    std::list<int>* l = &this->entries;
    l->clear();
    Pair key = MakePair(l, l->listHead);
    this->buckets.FUN_00519860(9, &key);
    this->mask = 1;
    this->maxIndex = 1;
    this->textureNames.Clear(false);
}
