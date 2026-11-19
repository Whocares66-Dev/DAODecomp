namespace Renderer {

class FrameBufferEffect {
public:
    int pad0[2];
    void* name;
    void BlendFrom(void* other, float t);
};

class FrameBufferEffects {
public:
    int unk0;
    FrameBufferEffect** first;
    FrameBufferEffect** last;
    unsigned char enabled;

    __forceinline unsigned Size() const {
        return (first == 0) ? 0 : (unsigned)(((char*)last - (char*)first) >> 2);
    }
    void* Find(void* name);
    void BlendValuesFrom(void* other, float t);
};

}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00456EE0
void Renderer::FrameBufferEffects::BlendValuesFrom(void* other, float t)
{
    if (other == 0) {
        return;
    }
    FrameBufferEffects* o = (FrameBufferEffects*)other;
    FrameBufferEffects* self = this;
    FrameBufferEffect** first = self->first;
    unsigned count = (first == 0) ? 0 : (((char*)self->last - (char*)first) >> 2);
    FrameBufferEffect** f;
    if (first != 0) {
        if (self->Size() != 0) {
            if (first > self->last) {
                _invalid_parameter_noinfo();
            }
            if (first >= self->last) {
                _invalid_parameter_noinfo();
            }
            f = first;
        } else {
            f = 0;
        }
    } else {
        f = 0;
    }
    for (unsigned i = 0; i < count; ++i) {
        FrameBufferEffect* e = f[i];
        void* found = o->Find(&e->name);
        if (found != 0) {
            f[i]->BlendFrom(found, t);
        }
    }
}
