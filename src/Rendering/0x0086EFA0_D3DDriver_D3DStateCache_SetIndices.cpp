namespace std {
template<class T>
struct vector {
    int pad[3];
    void resize(unsigned int new_size);
    T* back();
};
}

namespace D3DDriver {
struct D3DStateChange {
    int pad[4];
};

class D3DStateCache {
public:
    int pad0[0x30d8 / 4];
    void* lastIndexBuffer;      // +0x30D8
    int pad1[(0x61b0 - 0x30d8 - 4) / 4];
    void* indexBuffer;          // +0x61B0
    std::vector<D3DStateChange> stateChanges;  // +0x61B4
    int pad2[(0x7198 - 0x61b4 - 12) / 4];
    unsigned int stateSerial;   // +0x7198
    unsigned int stateCounter;  // +0x719C
    void SetIndices(void* index_buffer, bool force);
};
}

// FUNCTION: 0x0086EFA0
void D3DDriver::D3DStateCache::SetIndices(void* index_buffer, bool force) {
    if (force || indexBuffer != index_buffer) {
        indexBuffer = index_buffer;
        if (!force && lastIndexBuffer == index_buffer) {
            stateSerial = 0;
            return;
        }
        stateCounter = stateCounter + 1;
        unsigned int n = stateCounter;
        stateSerial = n;
        std::vector<D3DStateChange>& v = stateChanges;
        int count;
        if (v.pad[1] == 0) {
            count = 0;
        } else {
            count = (v.pad[2] - v.pad[1]) >> 4;
        }
        v.resize(count + 1);
        D3DStateChange* p = v.back();
        ((unsigned int*)p)[1] = n;
        ((unsigned int*)p)[0] = 0xf;
    }
}
