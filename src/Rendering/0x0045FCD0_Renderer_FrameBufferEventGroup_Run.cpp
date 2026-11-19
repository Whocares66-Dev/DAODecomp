extern void _invalid_parameter_noinfo();

namespace Renderer {
class FrameBufferFilter {
public:
    void Execute();
};

class FrameBufferEventGroup {
public:
    int pad0[8];                 // +0x00 .. +0x1C
    int unk20;                   // +0x20
    int pad1[2];                 // +0x24 .. +0x28
    FrameBufferFilter** first;   // +0x2C
    FrameBufferFilter** last;    // +0x30
    void Run(int event);
};
}

// FUNCTION: 0x0045FCD0
void Renderer::FrameBufferEventGroup::Run(int event)
{
    if (event == unk20) {
        FrameBufferFilter** begin = first;
        FrameBufferFilter** base;
        int n = begin == 0 ? 0 : last - begin;
        if (n != 0) {
            if (begin > last) {
                _invalid_parameter_noinfo();
            }
            if (begin >= last) {
                _invalid_parameter_noinfo();
            }
            base = begin;
        } else {
            base = 0;
        }
        int count = first == 0 ? 0 : last - first;
        for (unsigned i = 0; i < (unsigned)count; ++i) {
            base[i]->Execute();
        }
    }
}
