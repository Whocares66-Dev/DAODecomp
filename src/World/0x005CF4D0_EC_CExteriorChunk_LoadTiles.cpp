namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* s) const;
};
template<class T> class vector {
public:
    bool empty();
};
}

#pragma pack(push, 1)
class CResRef {
public:
    CResRef(const std::wstring& wstring);
    int a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p; char q;
};

struct RefStorage { char pad1, pad2, pad3; CResRef ref; __forceinline RefStorage(const std::wstring& s) : ref(s) {} };
#pragma pack(pop)
namespace EC {
class CExteriorChunk {
public:
    CExteriorChunk(int id, int cellIndex, void* name);
    virtual ~CExteriorChunk();
    virtual void vf04();
    virtual void vf08();
    int pad0[3];
    void* owner;
    int pad1[(0x270 - 0x14) / 4];
    bool rmlLoaded;          // +0x270
    char pad2[0x308 - 0x271];
    std::wstring names[2];   // +0x308, stride 0x1c
    std::vector<void*> list; // +0x340
    bool LoadTileLevel(int level, void* rmlRef, void* header);
    bool LoadTiles(void* layout);
};
}

__forceinline bool LoadLevelWithRef(EC::CExteriorChunk* chunk, int level, const std::wstring& name, void*& layout) { RefStorage storage(name); return chunk->LoadTileLevel(level, &storage.ref, layout); }

// FUNCTION: 0x005CF4D0
bool EC::CExteriorChunk::LoadTiles(void* layout)
{


    if (list.empty()) {
        int level = 0;
        std::wstring* name = &names[0];
        do {
            
            bool failed = !LoadLevelWithRef(this, level, *name + L".rml", layout);
            if (failed) {
                return false;
            }
            level = level + 1;
            name = name + 1;
        } while (level < 2);
    }
    rmlLoaded = true;
    return true;
}







