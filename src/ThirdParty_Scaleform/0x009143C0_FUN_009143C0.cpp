// Candidate for 0x0054F860 GraphicsStructures::Object::GetBoundsBoxInterface.

namespace GraphicsStructures {
class Object;

class Object {
public:
    void* GetBoundsBoxInterface();
private:
    int pad0[0xc / 4];
    Object* boundsBox;
};
}

// FUNCTION: 0x009143C0
void* GraphicsStructures::Object::GetBoundsBoxInterface()
{
    if (boundsBox != 0) {
        return (char*)boundsBox + 16;
    }
    return 0;
}
