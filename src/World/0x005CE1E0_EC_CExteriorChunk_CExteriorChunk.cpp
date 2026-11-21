extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T& At(unsigned i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
};
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace EC { class ChunkTile {
public:
    ~ChunkTile();
}; }

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool freeMemory);
};
}

namespace EC {
class ModelPlacementArray {
public:
    ~ModelPlacementArray();
    char* base;
    int unk4;
    int unk8;
};
}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded() = 0;
    virtual void EnsureFrameBufferEffects();
    int pad0[(0x2e4 - 4) / 4];
    void QueueFreeLevelMemory(int level);
};

namespace EC {
class CExteriorChunk : public IRoomLayout {
public:
    virtual ~CExteriorChunk();
    virtual bool IsLoaded();
    std::wstring name;
    int detailRefs[2];
    std::wstring names[2];
    std::vector<ChunkTile*> chunks;
    EC::ModelPlacementArray placements;
};
}

// FUNCTION: 0x005CE1E0
EC::CExteriorChunk::~CExteriorChunk()
{
    for (unsigned i = 0; i < chunks.size(); ++i) {
        delete chunks.At(i);
    }
    ((ECBase::ECDynArray<unsigned int>*)&chunks)->Clear(false);
    QueueFreeLevelMemory(0);
}
