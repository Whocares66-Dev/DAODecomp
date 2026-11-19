namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
class FrameBufferInstruction {
public:
    char pad0[4];
    bool unk4;
};

class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
    void AddInstruction(void* instruction);
private:
    char pad0[0x20];
    std::vector<void*> instructions; // +0x24
};
}

// FUNCTION: 0x00460570
void Renderer::FrameBufferFilter::AddInstruction(void* instruction)
{
    if (((Renderer::FrameBufferInstruction*)instruction)->unk4)
        instructions.push_back(instruction);
}
