namespace D3DDriver {
struct D3DStateChange {
    int a;
    int b;
    void* c;
    int d;
};
}

namespace std {
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    void resize(unsigned int new_size);
    T* back();
};
}

namespace D3DDriver {
class D3DStateCache {
public:
    int unk0;
    void* field4;
    int pad0[(0x30dc - 8) / 4];
    void* vertexShader30dc;
    int pad1[(0x61b4 - 0x30e0) / 4];
    std::vector<D3DStateChange> stateChanges;
    int field61c4;
    int pad2[(0x719c - 0x61c8) / 4];
    int counter719c;
    void SetVertexShader(void* vertex_shader, bool force);
};
}

// FUNCTION: 0x0086E9E0
void D3DDriver::D3DStateCache::SetVertexShader(void* vertex_shader, bool force) {
    if (force || vertexShader30dc != vertex_shader) {
        vertexShader30dc = vertex_shader;
        if (!force && field4 == vertex_shader) {
            field61c4 = 0;
            return;
        }
        counter719c = counter719c + 1;
        std::vector<D3DStateChange>* sc = &stateChanges;
        int v = counter719c;
        field61c4 = v;
        int n;
        if (sc->first == 0) {
            n = 0;
        } else {
            n = ((int)sc->last - (int)sc->first) >> 4;
        }
        sc->resize(n + 1);
        D3DStateChange* p = sc->back();
        p->b = v;
        p->a = 0;
        p->c = vertex_shader;
    }
}
