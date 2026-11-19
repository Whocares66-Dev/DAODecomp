// Candidate for 0x00455AC0 Renderer::GetPreallocatedResource.

class Renderer {
public:
    class FrameBufferEffects {
    public:
        static void** s_preallocatedResources;
    };

    static void* GetPreallocatedResource(int index);
};

// FUNCTION: 0x00455AC0
void* __cdecl Renderer::GetPreallocatedResource(int index)
{
    void* r = 0;
    if (index > 0 && (unsigned)index <= 1)
        r = Renderer::FrameBufferEffects::s_preallocatedResources[index - 1];
    return r;
}
