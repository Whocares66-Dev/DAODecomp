// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ. Shape: class with members `stdext::hash_map<unsigned,std::wstring> map;` (at +0) and `std::wstring name;` (+0x28); copy ctor `: map(other.map) {}`. Only remaining mismatch is a NAME issue: the call at +0x2d goes to 0x005CDC80, which the library names stdext::hash_map<unsigned int,std::wstring>::hash_map_copy, but the checker resolves my hash_map copy ctor to that address, so it is the hash_map copy constructor. NAME: 0x005CDC80 hash_map_copy cannot be right because it is invoked as the copy constructor of the hash_map member (ecx=this, one pointer arg, no other call sequence); the library name should be the copy ctor (stdext::hash_map<unsigned int,std::wstring>::hash_map). Per rules, not faked.
// Candidate for 0x005CED70 EC::ModelPlacementOverrides::ModelPlacementOverrides_copy

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int unk[7];
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    int unk0[10];
    hash_map(const hash_map& other);
    ~hash_map();
    void* hash_map_copy(void* other);
};
}

namespace EC {
class ModelPlacementOverrides {
public:
    ModelPlacementOverrides(const ModelPlacementOverrides& other);
    stdext::hash_map<unsigned int, std::wstring> map;
    std::wstring name;
};

// FUNCTION: 0x005CED70
ModelPlacementOverrides::ModelPlacementOverrides(const ModelPlacementOverrides& other)
    : map(other.map) {
}
}
