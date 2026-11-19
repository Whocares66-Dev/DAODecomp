namespace Renderer {

class FrameBufferEffect;

class FrameBufferEffects {
public:
    int unk0;
    FrameBufferEffect** first;
    FrameBufferEffect** last;
    unsigned char enabled;

    void Sort();
};

}

namespace std {
void _Sort(Renderer::FrameBufferEffect** first, Renderer::FrameBufferEffect** last, int ideal, int pred);
}

void _invalid_parameter_noinfo();

// FUNCTION: 0x00457250
void Renderer::FrameBufferEffects::Sort()
{
    union { unsigned char c; int i; } flag;
    Renderer::FrameBufferEffect** lastp = this->last;
    flag.c = 0;
    if (this->first > lastp) {
        _invalid_parameter_noinfo();
    }
    Renderer::FrameBufferEffect** firstp = this->first;
    if (firstp > this->last) {
        _invalid_parameter_noinfo();
    }
    std::_Sort(firstp, lastp, (int)(lastp - firstp), flag.i);
}
