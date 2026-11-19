namespace std {
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    void resize(unsigned int new_size);
    T* back();
};
}

namespace D3DDriver {

struct D3DStateChange {
    int type;
    int value;
    int state;
    int pad;
};

class D3DStateCache {
public:
    int pad0[0x208c / 4];
    int shadowState[(0x5164 - 0x208c) / 4];
    int stateValue[(0x61b4 - 0x5164) / 4];
    std::vector<D3DStateChange> stateChanges;
    int pad1[(0x61cc - 0x61c0) / 4];
    int stateStamp[(0x719c - 0x61cc) / 4];
    int counter719c;
    void SetRenderState(int state, int value, bool force);
};

}

// FUNCTION: 0x0086EB00
void D3DDriver::D3DStateCache::SetRenderState(int state, int value, bool force) {
    int s = state;
    if (force || stateValue[s] != value) {
        stateValue[s] = value;
        if (!force && shadowState[s] == value) {
            stateStamp[s] = 0;
            return;
        }
        counter719c = counter719c + 1;
        int stamp = counter719c;
        stateStamp[s] = stamp;
        std::vector<D3DStateChange>* v = &stateChanges;
        int size = v->first == 0 ? 0 : v->last - v->first;
        v->resize(size + 1);
        D3DStateChange* p = v->back();
        p->value = stamp;
        p->type = 8;
        p->state = s;
    }
}
