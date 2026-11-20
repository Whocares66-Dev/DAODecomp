void __cdecl _invalid_parameter_noinfo();

extern unsigned char g_frameEffectsEnabled;

namespace Renderer {

class FrameBufferEffect {
public:
    virtual void vf00();
    virtual void Run(void* arg);
    char pad4[0x88 - 4];
    unsigned char availability88;
};

class FrameBufferEffects {
public:
    int unk0;
    FrameBufferEffect** first;
    FrameBufferEffect** last;
    int unkC;
    unsigned char enabled;

    void SendEvent(void* arg);
};

}

// FUNCTION: 0x00456C10
void Renderer::FrameBufferEffects::SendEvent(void* arg)
{
    if (enabled == 0) {
        return;
    }
    FrameBufferEffect** cur = first;
    int n = 0;
    if (cur != 0) {
        n = ((int)last - (int)cur) >> 2;
    }
    FrameBufferEffect** begin;
    if (cur != 0 && n != 0) {
        if (cur > last) {
            _invalid_parameter_noinfo();
        }
        if (cur >= last) {
            _invalid_parameter_noinfo();
        }
        begin = cur;
    } else {
        begin = 0;
    }
    unsigned int count = first == 0 ? 0 : ((int)last - (int)first) >> 2;
    unsigned char on = g_frameEffectsEnabled;
    for (unsigned int i = 0; i < count; ++i) {
        FrameBufferEffect* e = begin[i];
        if (on != 0 || e->availability88 != 0) {
            e->Run(arg);
        }
    }
}
