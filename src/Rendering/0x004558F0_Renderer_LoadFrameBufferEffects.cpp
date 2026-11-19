namespace Renderer {

void __cdecl ProcessFBEffectRequests();

class FrameBufferEffect {
public:
    static int __cdecl LoadEffectFile(void* fileName, void* effectsOut);
};

int __cdecl LoadFrameBufferEffects(void* fileName, void* effectsOut);

}

// FUNCTION: 0x004558F0
int __cdecl Renderer::LoadFrameBufferEffects(void* fileName, void* effectsOut)
{
    int result = Renderer::FrameBufferEffect::LoadEffectFile(fileName, effectsOut);
    Renderer::ProcessFBEffectRequests();
    return result;
}
