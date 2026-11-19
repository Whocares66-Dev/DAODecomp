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

struct StreamSlot {
    void* vertexBuffer;
    int offset;
    int stride;
};

class D3DStateCache {
public:
    int pad0[0x2fd8 / 4];
    StreamSlot prev[16];
    int pad1[(0x60b0 - 0x3098) / 4];
    StreamSlot cur[16];
    int pad2[(0x61b4 - 0x6170) / 4];
    std::vector<D3DStateChange> stateChanges;
    int pad3[(0x7118 - 0x61c0) / 4];
    int stateStamp[16];
    int pad4[(0x719c - 0x7158) / 4];
    int counter719c;
    int pad5[(0x71ac - 0x71a0) / 4];
    unsigned int streamCount;
    void SetStreamSource(unsigned int stream, void* vertex_buffer, int offset, int stride, bool force);
};
}

// FUNCTION: 0x0086EE20
void D3DDriver::D3DStateCache::SetStreamSource(unsigned int stream, void* vertex_buffer, int offset, int stride, bool force) {
    if (stream < streamCount) {
        if (!force && cur[stream].vertexBuffer == vertex_buffer) {
            StreamSlot* c = &cur[stream];
            if (c->offset == offset && c->stride == stride) {
                return;
            }
        }
        StreamSlot* c = &cur[stream];
        c->vertexBuffer = vertex_buffer;
        c->offset = offset;
        c->stride = stride;
        if (!force) {
            StreamSlot* pv = &prev[stream];
            if (pv->vertexBuffer == vertex_buffer && pv->offset == offset && pv->stride == stride) {
                stateStamp[stream] = 0;
                return;
            }
        }
        counter719c = counter719c + 1;
        int stamp = counter719c;
        stateStamp[stream] = stamp;
        std::vector<D3DStateChange>* vec = &stateChanges;
        int n;
        if (vec->first == 0) {
            n = 0;
        } else {
            n = ((char*)vec->last - (char*)vec->first) >> 4;
        }
        vec->resize(n + 1);
        int* p = (int*)vec->back();
        p[0] = 0xd;
        p[1] = stamp;
        p[2] = (int)stream;
    }
}
