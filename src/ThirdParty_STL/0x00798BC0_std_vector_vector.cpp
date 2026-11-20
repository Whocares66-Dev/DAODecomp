namespace std {
struct EquipmentSet {
    EquipmentSet();
    EquipmentSet(const EquipmentSet& other);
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

// FUNCTION: 0x00798BC0
ECBase::ECDynArray::ECDynArray(unsigned int count)
{
    if (count > 0) {
        ((std::vector<std::EquipmentSet>*)this)->resize(count, std::EquipmentSet());
    }
}
