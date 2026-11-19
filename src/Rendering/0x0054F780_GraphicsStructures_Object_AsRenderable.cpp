namespace GraphicsStructures {
class Object {
public:
    void* AsRenderable();
};
}

// FUNCTION: 0x0054F780
void* GraphicsStructures::Object::AsRenderable()
{
    char* base = (char*)this - 8;
    if (base != 0) {
        return (char*)this - 4;
    }
    return 0;
}
