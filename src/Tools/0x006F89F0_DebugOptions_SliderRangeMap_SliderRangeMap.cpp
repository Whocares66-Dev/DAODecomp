// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: all 129 bytes of the ctor body match (0 bytes differ). Only the compiler-generated EH cleanup __ehhandler$??0SliderRangeMap (0xaa892d, 10 bytes) differs. Shape that works: MapHead member (void* p, int unk4; ctor calls std::map::_Buynode and sets bits/links, unk4=0; out-of-line ~MapHead()) at +4, std::wstring name at +0xc (stand-in int pad[7], ~wstring declared), Range{float a,b; ctor zeroes} at +0x28; body copies float params as ints via int lo=*(int*)&defaultMin. The out-of-line ~MapHead gives the EH frame; the cleanup target is unknown (the handler calls something other than my ~MapHead, or inlines a different dtor). Suspect the MapHead's cleanup is a std::map dtor/_Tidy call, not named in packet. NAME: none.
namespace TexManager { struct TextureShape; struct PoolEntry; }

namespace std {
template<class K, class V> struct map {
    static void* _Buynode();
};
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[7];
};
}

namespace DebugOptions {
struct MapHead {
    void* p;
    int unk4;
    MapHead() {
        p = std::map<TexManager::TextureShape, int>::_Buynode();
        ((unsigned char*)p)[0x31] = 1;
        ((void**)p)[1] = p;
        ((void**)p)[0] = p;
        ((void**)p)[2] = p;
        unk4 = 0;
    }
    ~MapHead();
};

struct Range {
    float a;
    float b;
    Range() : a(0), b(0) {}
};

class SliderRangeMap {
public:
    SliderRangeMap(float defaultMin, float defaultMax);
private:
    int unk0;
    MapHead head;
    std::wstring name;
    Range range;
};
}

// FUNCTION: 0x006F89F0
DebugOptions::SliderRangeMap::SliderRangeMap(float defaultMin, float defaultMax)
{
    int lo = *(int*)&defaultMin;
    int hi = *(int*)&defaultMax;
    *(int*)&range.a = lo;
    *(int*)&range.b = hi;
}
