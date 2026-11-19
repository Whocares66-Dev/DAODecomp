namespace std {
template <class T>
struct vector {
    int pad[4];
    void push_back(const T& v);
    void VectorClear(char c);
};
}

namespace Core {
template <class T>
struct Vec {
    void VectorClear(char c);
};
}

class D3DDriver {
public:
    class D3DBatch {
    public:
        char pad0[0x20];
        std::vector<void*> vertexStreams;        // +0x20
        std::vector<unsigned> streamNumbers;     // +0x30
        std::vector<unsigned> streamOffsets;     // +0x40
        std::vector<unsigned> streamStrides;     // +0x50

        void AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear);
    };
};

// FUNCTION: 0x00871110
void D3DDriver::D3DBatch::AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear)
{
    if (clear) {
        vertexStreams.VectorClear(0);
    }
    void* s = stream;
    vertexStreams.push_back(s);
    streamNumbers.push_back(number);
    streamOffsets.push_back(offset);
    streamStrides.push_back(stride);
}
