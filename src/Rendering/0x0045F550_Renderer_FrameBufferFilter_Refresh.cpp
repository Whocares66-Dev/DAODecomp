extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Renderer {
class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction();
    virtual void Execute();
    virtual void Refresh();
};
}
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { if (!first) return 0; return (unsigned)(last-first); }
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
};
}
namespace Renderer {
class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
    void Refresh();
    int pad4[8];
    std::vector<FrameBufferInstruction*> instructions;
};
}
// FUNCTION: 0x0045F550
void Renderer::FrameBufferFilter::Refresh() {
    unsigned i = 0;
    while (i < instructions.size()) {
        instructions[i]->Refresh();
        ++i;
    }
}
