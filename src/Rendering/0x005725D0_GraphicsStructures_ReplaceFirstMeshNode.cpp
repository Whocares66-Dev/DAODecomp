// Candidate for 0x005725D0 GraphicsStructures::ReplaceFirstMeshNode.

class GraphicsStructures {
public:
    static void __stdcall ReplaceFirstMeshNode(void* objectIface, void* mesh);
};

typedef void* (__thiscall *GetNodeFn)(void* self);
typedef void (__thiscall *AttachFn)(void* self, void* mesh);
typedef void (__thiscall *SetFlagFn)(void* self, int flags);

// FUNCTION: 0x005725D0
void __stdcall GraphicsStructures::ReplaceFirstMeshNode(void* objectIface, void* mesh)
{
    void* node = ((GetNodeFn)(*(void***)objectIface)[0x64 / 4])(objectIface);
    if (node != 0) {
        void** nvt = *(void***)node;
        ((AttachFn)nvt[0x1c / 4])(node, mesh);
        ((SetFlagFn)(*(void***)objectIface)[0x9c / 4])(objectIface, 0x200);
    }
}
