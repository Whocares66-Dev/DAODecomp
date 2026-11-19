namespace FacialAnimation {
class IFaceAnimatable;
}

namespace GraphicsStructures {
class Object {
public:
    FacialAnimation::IFaceAnimatable* AsFaceAnimatable();
};
}

// FUNCTION: 0x0054F7A0
FacialAnimation::IFaceAnimatable* GraphicsStructures::Object::AsFaceAnimatable()
{
    if ((char*)this - 8 != 0) {
        return (FacialAnimation::IFaceAnimatable*)((char*)this + 8);
    }
    return 0;
}
