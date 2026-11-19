namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    ObjectNodeMesh(void* owner, void* blueprint);
    ~ObjectNodeMesh();
    static void* __cdecl Construct(void* where, void* owner, void* blueprint);
};
}

inline void* operator new(unsigned, void* p) { return p; }
inline void operator delete(void*, void*) {}

// FUNCTION: 0x0057CB20
void* __cdecl GraphicsStructures::ObjectNodeMesh::Construct(void* where, void* owner, void* blueprint)
{
    return new (where) ObjectNodeMesh(owner, blueprint);
}
