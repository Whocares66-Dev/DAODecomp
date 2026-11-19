namespace GraphicsStructures {
class Object {
public:
    void SetFlagBits(unsigned int mask);
    void OnFlagsChanged(unsigned int oldFlags);
private:
    int pad0[0x258 / 4];
    unsigned int flags;
};
}

// FUNCTION: 0x00549640
void GraphicsStructures::Object::SetFlagBits(unsigned int mask)
{
    unsigned int oldFlags = flags;
    flags = oldFlags | mask;
    reinterpret_cast<Object*>(reinterpret_cast<char*>(this) - 8)->OnFlagsChanged(oldFlags);
}
