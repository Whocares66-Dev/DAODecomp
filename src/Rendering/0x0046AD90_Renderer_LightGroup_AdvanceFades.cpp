extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Renderer {
class LightSlot {
public:
    int ref;
    int unk4;
    int state;
    float fadeTime;
};
}

namespace ECBase {
template<class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int pos) {
        if (!(pos < size())) { _invalid_parameter_noinfo(); }
        return *(first + pos);
    }
    void RemoveAt(unsigned int index);
};
}

namespace Renderer {
class LightGroup : public ECBase::ECDynArray<Renderer::LightSlot*> {
public:
    void RemoveSlot(unsigned int index);
    int AdvanceFades(unsigned char force);
};
}

struct GraphicsStub {
    char pad0[0x3c];
    float frameStep;
};

extern GraphicsStub* g_graphics;
extern Renderer::LightSlot* DAT_00C1EF24;

// FUNCTION: 0x0046AD90
int Renderer::LightGroup::AdvanceFades(unsigned char force)
{
    static const float s_fadeOutSeconds = 0.25f;
    if (size() == 0)
        return 0;
    int removed = 0;
    int i = (int)size() - 1;
    while (i >= 0) {
        LightSlot** p;
        if ((unsigned int)i < size())
            p = (LightSlot**)&(*this)[i];
        else
            p = &DAT_00C1EF24;
        LightSlot* slot = *p;
        if (slot->ref == 0) {
            RemoveSlot((unsigned int)i);
        } else {
            int st = slot->state;
            if (st != 2) {
                float f = g_graphics->frameStep + slot->fadeTime;
                slot->fadeTime = f;

                if (force != 0 || f > s_fadeOutSeconds) {
                    if (st == 1) {
                        slot->state = 2;
                        slot->fadeTime = 0.0f;
                    } else if (st == 3) {
                        RemoveSlot((unsigned int)i);
                        removed = removed + 1;
                    }
                }
            }
        }
        i = i - 1;
    }
    return removed;
}

