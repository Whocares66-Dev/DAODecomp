namespace GraphicsStructures {
class Object {
public:
    void ClearFlagBits(unsigned int mask);
    void OnFlagsChanged(unsigned int oldFlags);
private:
    int pad0[0x258 / 4];
    unsigned int flags;
};
}

// FUNCTION: 0x00549660
void GraphicsStructures::Object::ClearFlagBits(unsigned int mask)
{
    unsigned int oldFlags = flags;
    flags = ~mask & oldFlags;
    if ((~mask & oldFlags) != oldFlags) {
        Object* outer = reinterpret_cast<Object*>(reinterpret_cast<char*>(this) - 8);
        outer->OnFlagsChanged(oldFlags);
        return;
    }
}
