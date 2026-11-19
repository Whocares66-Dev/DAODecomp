namespace std {
template<class T>
struct vector {
    int unk0;
    int first;
    int last;
    void resize(unsigned int new_size);
    void* back();
};
}

namespace D3DDriver {
class D3DStateCache {
public:
    int pad0[0x2c54 / 4];
    int field2c54[(0x5d2c - 0x2c54) / 4];
    int field5d2c[(0x61b4 - 0x5d2c) / 4];
    std::vector<int> stateChanges;      // +0x61b4
    int pad1[(0x6d94 - 0x61c0) / 4];
    int field6d94[(0x719c - 0x6d94) / 4];
    int counter719c;
    void SetSamplerState(int sampler, int type, int value, bool force);
};
}

// FUNCTION: 0x0086ECD0
void D3DDriver::D3DStateCache::SetSamplerState(int sampler, int type, int value, bool force) {
    if (force || field5d2c[type + sampler * 14] != value) {
        field5d2c[type + sampler * 14] = value;
        if (!force && field2c54[type + sampler * 14] == value) {
            field6d94[type + sampler * 14] = 0;
            return;
        }
        int stamp = ++counter719c;
        field6d94[type + sampler * 14] = stamp;
        std::vector<int>& changes = stateChanges;
        int n;
        if (changes.first == 0) {
            n = 0;
        } else {
            n = (changes.last - changes.first) >> 4;
        }
        changes.resize(n + 1);
        int* e = (int*)changes.back();
        e[1] = stamp;
        e[0] = 0xb;
        e[2] = sampler;
        e[3] = type;
    }
}
