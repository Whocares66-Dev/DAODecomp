namespace std {
template<class T>
struct vector {
    int unk0;
    void* first;
    void* last;
    void resize(unsigned int new_size);
    void* back();
};
}

namespace D3DDriver {
struct D3DStateChange {
    int type;
    unsigned int value;
    int stage;
};

class D3DStateCache {
public:
    int pad0[0x23d4 / 4];
    void* field23d4[(0x54ac - 0x23d4) / 4];
    void* field54ac[(0x61b4 - 0x54ac) / 4];
    std::vector<D3DStateChange> stateChanges;
    int pad5[(0x6514 - 0x61c0) / 4];
    unsigned int field6514[(0x719c - 0x6514) / 4];
    unsigned int counter719c;
    void SetTexture(int stage, void* texture, bool force);
};
}

// FUNCTION: 0x0086EB90
void D3DDriver::D3DStateCache::SetTexture(int stage, void* texture, bool force) {
    if (force || field54ac[stage] != texture) {
        field54ac[stage] = texture;
        if (!force && field23d4[stage] == texture) {
            field6514[stage] = 0;
            return;
        }
        counter719c = counter719c + 1;
        unsigned int v = counter719c;
        field6514[stage] = v;
        std::vector<D3DStateChange>* vec = &stateChanges;
        int n;
        if (vec->first == 0) {
            n = 0;
        } else {
            n = ((char*)vec->last - (char*)vec->first) >> 4;
        }
        vec->resize(n + 1);
        D3DStateChange* p = (D3DStateChange*)vec->back();
        p->value = v;
        p->type = 9;
        p->stage = stage;
    }
}
