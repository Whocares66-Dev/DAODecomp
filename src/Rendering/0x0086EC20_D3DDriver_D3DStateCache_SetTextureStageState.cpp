namespace std {
template<class T>
struct vector {
    int proxy;
    int first;
    int last;
    int end;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)((last - first) >> 4);
    }
    void resize(unsigned int new_size);
    void* back();
};
}

struct D3DStateChange;

namespace D3DDriver {
class D3DStateCache {
public:
    int pad0[0x2414 / 4];
    int field2414[(0x54ec - 0x2414) / 4];
    int field54ec[(0x61b4 - 0x54ec) / 4];
    std::vector<D3DStateChange> stateChanges;
    int pad1[(0x6554 - 0x61c4) / 4];
    int field6554[(0x719c - 0x6554) / 4];
    int counter719c;
    void SetTextureStageState(int stage, int type, int value, bool force);
};
}

// FUNCTION: 0x0086EC20
void D3DDriver::D3DStateCache::SetTextureStageState(int stage, int type, int value, bool force) {
    if (force || field54ec[stage * 0x21 + type] != value) {
        int idx = stage * 0x21 + type;
        field54ec[idx] = value;
        if (!force && field2414[idx] == value) {
            field6554[idx] = 0;
            return;
        }
        counter719c = counter719c + 1;
        int n = counter719c;
        field6554[idx] = n;
        int count = stateChanges.size();
        stateChanges.resize(count + 1);
        int* p = (int*)stateChanges.back();
        p[1] = n;
        p[0] = 10;
        p[2] = stage;
        p[3] = type;
    }
}
