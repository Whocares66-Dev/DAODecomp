struct EquipmentSet {
    EquipmentSet();
    EquipmentSet(const EquipmentSet& other);
    ~EquipmentSet();
    int pad[8];
};

namespace std {
template <class T>
struct vector {
    void resize(unsigned int n) { resize(n, T()); }
    void resize(unsigned int n, T v);
};
}

// FUNCTION: 0x00798C30 std::vector<EquipmentSet>::resize
template void std::vector<EquipmentSet>::resize(unsigned int);
