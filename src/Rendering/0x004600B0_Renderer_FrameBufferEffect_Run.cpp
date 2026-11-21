// Candidate for 0x004600B0 Renderer::FrameBufferEffect::Run.

#include "Renderer/FrameBufferEventGroup.h"  // verified class header (tools/adopt.py)
extern unsigned int g_graphicsDetailLevel;

namespace std {
template<class T> class vector {
public:
    T* begin();
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace Renderer {


class FrameBufferEffect {
public:
    void Run(int event);
private:
    void BroadcastEvent(int event);
    char pad0[4];
    unsigned char enabled;
    int pad1[7];
    std::vector<FrameBufferEventGroup*> stages;
    char pad2[0x84 - 0x34];
    int minLod;
};
}

// FUNCTION: 0x004600B0
void Renderer::FrameBufferEffect::Run(int event) {
    if (enabled != 0 && minLod <= (int)g_graphicsDetailLevel) {
        BroadcastEvent(event);
        std::vector<FrameBufferEventGroup*>* v = &stages;
        FrameBufferEventGroup** items = (FrameBufferEventGroup**)v->begin();
        FrameBufferEventGroup** first = v->first;
        int count;
        if (first == 0) {
            count = 0;
        } else {
            count = ((int)v->last - (int)first) >> 2;
        }
        for (int i = 0; i < count; ++i) {
            items[i]->Run(event);
        }
    }
}
