namespace Renderer {
class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
};
class FBFloat32Resource {
public:
    char pad0[4];
    int kind;
    char pad1[0x28];
    float rangeMin;
    void SetValue(float v);
    float GetValue();
};
}

class ScreenFade {
public:
    Renderer::FrameBufferEffect* blurEffect;
    Renderer::FBFloat32Resource* blurTime;
    Renderer::FBFloat32Resource* blurFadeOutStart;
    Renderer::FBFloat32Resource* blurDirection;
    int blurState;

    void SetBlurState(int mode);
};

// FUNCTION: 0x0064C420
void ScreenFade::SetBlurState(int mode)
{
    int state = mode;
    if (blurEffect != 0) {
        if (mode == 0) {
            if (blurState != 0) {
                blurEffect->SetEnabled(true);
                Renderer::FBFloat32Resource* d = blurDirection;
                if (d != 0) {
                    switch (d->kind) {
                    case 3:
                        d->SetValue(0.0f);
                        break;
                    case 5:
                        d->rangeMin = 0.0f;
                        break;
                    }
                }
            }
        }
        else if (mode == 1) {
            if (blurState != 1) {
                float v = 0.0f;
                Renderer::FBFloat32Resource* t = blurTime;
                if (t != 0) {
                    switch (t->kind) {
                    case 3:
                        v = t->GetValue();
                        break;
                    case 5:
                        v = t->rangeMin;
                        break;
                    }
                }
                Renderer::FBFloat32Resource* f = blurFadeOutStart;
                if (f != 0) {
                    switch (f->kind) {
                    case 3:
                        f->SetValue(v);
                        break;
                    case 5:
                        f->rangeMin = v;
                        break;
                    }
                }
                Renderer::FBFloat32Resource* d = blurDirection;
                if (d != 0) {
                    switch (d->kind) {
                    case 3:
                        d->SetValue(1.0f);
                        break;
                    case 5:
                        d->rangeMin = 1.0f;
                        break;
                    }
                }
            }
        }
        else if (mode == 2) {
            if (blurState != 2) {
                blurEffect->SetEnabled(false);
            }
        }
    }
    blurState = state;
}
