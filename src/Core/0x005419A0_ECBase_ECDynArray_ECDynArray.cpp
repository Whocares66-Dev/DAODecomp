namespace GraphicsStructures {
struct AgeMapKey {
    AgeMapKey();
    AgeMapKey(const AgeMapKey& other);
    int pad[8];
};
}

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n, T v);
    int pad0;
    int unk4;
    int unk8;
    int unkC;
};
}

namespace ECBase {
struct DynBase {
    DynBase() {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    ~DynBase();
    int pad0;
    int unk4;
    int unk8;
    int unkC;
};
class ECDynArray : public DynBase {
public:
    ECDynArray(unsigned int count);
};
}

// FUNCTION: 0x005419A0
ECBase::ECDynArray::ECDynArray(unsigned int count)
{
    if (count > 0) {
        ((std::vector<GraphicsStructures::AgeMapKey>*)this)->resize(count, GraphicsStructures::AgeMapKey());
    }
}
