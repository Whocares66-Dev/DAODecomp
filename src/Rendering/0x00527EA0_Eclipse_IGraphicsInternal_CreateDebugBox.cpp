// Candidate for 0x00527EA0 Eclipse::IGraphicsInternal::CreateDebugBox.

namespace GraphicsStructures {
void * __cdecl CreateBoxPrimitive(void* corner, void* size, int physics, int ownerId, int flagA, int flagB, float lifetime);
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void * CreateDebugBox(void * min, void * max);
};
}

// FUNCTION: 0x00527EA0
void * Eclipse::IGraphicsInternal::CreateDebugBox(void * min, void * max)
{
    return GraphicsStructures::CreateBoxPrimitive(min, max, 0, -1, 0, 0, 10.0f);
}
