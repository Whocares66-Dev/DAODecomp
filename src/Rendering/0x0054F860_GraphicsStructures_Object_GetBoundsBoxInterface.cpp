// Candidate for 0x0054F860 GraphicsStructures::Object::GetBoundsBoxInterface.

namespace GraphicsStructures {
class Object;

class Object {
public:
    void* GetBoundsBoxInterface();
private:
    int pad0[0x248 / 4];
    Object* boundsBox;
};
}

// FUNCTION: 0x0054F860
void* GraphicsStructures::Object::GetBoundsBoxInterface()
{
    if (boundsBox != 0) {
        return (char*)boundsBox + 8;
    }
    return 0;
}
