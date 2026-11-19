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
    int pad0[0x1148 / 4];
    void* field1148;
    int pad1[(0x4220 - 0x114c) / 4];
    void* pixelShader4220;
    int pad2[(0x61b4 - 0x4224) / 4];
    std::vector<D3DStateChange> stateChanges;
    int pad3[(0x61c8 - 0x61c0) / 4];
    int field61c8;
    int pad4[(0x719c - 0x61cc) / 4];
    int counter719c;
    void SetPixelShader(void* pixel_shader, bool force);
};
}

// FUNCTION: 0x0086EA70
void D3DDriver::D3DStateCache::SetPixelShader(void* pixel_shader, bool force) {
    if (force || pixelShader4220 != pixel_shader) {
        pixelShader4220 = pixel_shader;
        if (!force && field1148 == pixel_shader) {
            field61c8 = 0;
            return;
        }
        counter719c = counter719c + 1;
        int v = counter719c;
        field61c8 = v;
        std::vector<D3DStateChange>* vec = &stateChanges;
        int n;
        if (vec->first == 0) {
            n = 0;
        } else {
            n = ((char*)vec->last - (char*)vec->first) >> 4;
        }
        vec->resize(n + 1);
        int* p = (int*)vec->back();
        p[1] = v;
        p[0] = 4;
        p[2] = (int)pixel_shader;
    }
}
