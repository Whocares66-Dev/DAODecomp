namespace std {
template<class K, class V> struct map {
    V& operator[](const K& key);
    void FUN_005197F0(const K& key);
};
}

namespace GraphicsStructures {
class SplatObjectVertexPool {
public:
    void ReleaseSlot(unsigned int id);
private:
    int pad0[0x40 / 4];
    unsigned int unk40;
    unsigned int unk44;
    int pad1[(0x4C - 0x48) / 4];
    std::map<unsigned int, void*> unk4C;
};
}

// FUNCTION: 0x00562DB0
void GraphicsStructures::SplatObjectVertexPool::ReleaseSlot(unsigned int id)
{
    unk4C[id];
    unk44 = unk44 + 1;
    unk40 = unk40 - 1;
    unk4C.FUN_005197F0(id);
}
