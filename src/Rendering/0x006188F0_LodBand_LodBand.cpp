// Candidate for 0x006188F0 LodBand::LodBand.

struct LodMapTraits {};

struct LodKey {
    unsigned int a, b, c, d;
};

namespace std {
template<class T>
class _Tree {
public:
    _Tree(LodKey key);
};
}

struct Stub {
    const LodKey* Reset_Id_0x00_Floats_0x08_0x0C();
};

class LodBand {
public:
    LodBand();
    float f0;
    float f4;
    float f8;
    float fC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C[4];
};

// FUNCTION: 0x006188F0
LodBand::LodBand()
{
    f0 = 0.0f;
    f4 = 0.0f;
    unk14 = 0;
    f8 = 0.0f;
    unk18 = -1;
    fC = 0.0f;
    LodKey buf;
    const LodKey* p = reinterpret_cast<Stub*>(&buf)->Reset_Id_0x00_Floats_0x08_0x0C();
    LodKey k = *p;
    reinterpret_cast<std::_Tree<LodMapTraits>*>(unk1C)->std::_Tree<LodMapTraits>::_Tree(k);
}
