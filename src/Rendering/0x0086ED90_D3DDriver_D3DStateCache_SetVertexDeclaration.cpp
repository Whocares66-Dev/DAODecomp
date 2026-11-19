namespace D3DDriver {
struct D3DStateChange {
    int type;
    unsigned int value;
    int pad[1];
};
}

namespace std {
template<class T>
struct vector {
    int proxy;
    T* first;
    T* last;
    T* end;
    void resize(unsigned int new_size);
    T* back();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace D3DDriver {
class D3DStateCache {
public:
    int pad0[0x2fd4 / 4];
    void* decl2fd4;
    int pad1[(0x60ac - 0x2fd8) / 4];
    void* decl60ac;
    int pad2[(0x61b4 - 0x60b0) / 4];
    std::vector<D3DStateChange> stateChanges;
    int pad3[(0x7114 - 0x61c4) / 4];
    int field7114;
    int pad4[(0x719c - 0x7118) / 4];
    int counter719c;
    void SetVertexDeclaration(void* declaration, bool force);
};
}

// FUNCTION: 0x0086ED90
void D3DDriver::D3DStateCache::SetVertexDeclaration(void* declaration, bool force) {
    if (force || decl60ac != declaration) {
        decl60ac = declaration;
        if (!force && decl2fd4 == declaration) {
            field7114 = 0;
            return;
        }
        counter719c = counter719c + 1;
        std::vector<D3DStateChange>* v = &stateChanges;
        int id = counter719c;
        field7114 = id;
        int n;
        if (v->first == 0) {
            n = 0;
        } else {
            n = (int)((char*)v->last - (char*)v->first) >> 4;
        }
        v->resize(n + 1);
        D3DStateChange* c = v->back();
        c->value = id;
        c->type = 0xc;
    }
}
