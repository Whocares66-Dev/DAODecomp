namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    T* first;
    T* last;
    T* end;
    int unk;
};
}

class Core {
public:
    void VectorReserveIfLarger(unsigned int n);
};

namespace Renderer {

class FrameBufferEffects {
public:
    std::vector<unsigned int> values;
    unsigned char enabled;

    FrameBufferEffects(unsigned int reserve);
};

}

// FUNCTION: 0x004572D0
Renderer::FrameBufferEffects::FrameBufferEffects(unsigned int reserve)
    : values(0)
{
    enabled = 1;
    reinterpret_cast<Core*>(this)->VectorReserveIfLarger(reserve);
}
