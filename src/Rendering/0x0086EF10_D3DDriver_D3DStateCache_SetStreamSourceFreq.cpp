namespace std {
template<class T>
struct vector {
    void* unk0;
    void* first;
    void* last;
    void resize(unsigned int new_size);
    void* back();
};
}

namespace D3DDriver {
struct D3DStateChange;

class D3DStateCache {
public:
    int pad0[0x3098 / 4];
    int arr3098[(0x6170 - 0x3098) / 4];
    int arr6170[(0x61b4 - 0x6170) / 4];
    std::vector<D3DStateChange> stateChanges;
    int pad3[(0x7158 - 0x61c0) / 4];
    int arr7158[(0x719c - 0x7158) / 4];
    int counter719c;
    void SetStreamSourceFreq(int stream, int setting, bool force);
};
}

// FUNCTION: 0x0086EF10
void D3DDriver::D3DStateCache::SetStreamSourceFreq(int stream, int setting, bool force) {
    if (force || arr6170[stream] != setting) {
        arr6170[stream] = setting;
        if (!force && arr3098[stream] == setting) {
            arr7158[stream] = 0;
            return;
        }
        counter719c = counter719c + 1;
        int v = counter719c;
        arr7158[stream] = v;
        std::vector<D3DStateChange>* vec = &stateChanges;
        int n;
        if (vec->first == 0) {
            n = 0;
        } else {
            n = ((int)vec->last - (int)vec->first) >> 4;
        }
        vec->resize(n + 1);
        int* p = (int*)vec->back();
        p[1] = v;
        p[0] = 0xe;
        p[2] = stream;
    }
}
