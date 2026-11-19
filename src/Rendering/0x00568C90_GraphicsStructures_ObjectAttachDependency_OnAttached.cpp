namespace GraphicsStructures {
class ObjectAttachDependency {
public:
    char pad0[4];
    void* target;      // +0x4
    char pad1[0x24];
    void* child;       // +0x2C
    void OnAttached();
};
}

// FUNCTION: 0x00568C90
void GraphicsStructures::ObjectAttachDependency::OnAttached()
{
    if (target != 0 && child != 0) {
        void* sub = (char*)target + 8;
        void** vt = *(void***)sub;
        typedef void (__thiscall *Fn)(void*, void*);
        ((Fn)vt[0x13c / 4])(sub, (char*)child + 8);
    }
}
