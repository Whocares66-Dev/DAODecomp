class CCObject {
public:
    char pad0[0x3cc];
    float unk3CC;
    float GetInteractionRadius();
};
// FUNCTION: 0x006953D0
float CCObject::GetInteractionRadius()
{
    return unk3CC;
}
