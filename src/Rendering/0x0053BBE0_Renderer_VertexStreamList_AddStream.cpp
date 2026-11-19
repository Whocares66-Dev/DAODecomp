namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
}

namespace Renderer {

struct VertexStream {
    unsigned int index;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkC;
};

class VertexStreamList {
public:
    int pad0[1];
};

}

// FUNCTION: 0x0053BBE0
void __stdcall AddStream(unsigned int streamIndex, unsigned int unused, std::vector<Renderer::VertexStream>& streams)
{
    Renderer::VertexStream s;
    s.index = streamIndex;
    s.unkC = unused;
    s.unk4 = 0;
    s.unk8 = 0;
    streams.push_back(s);
}
