class CCObject {
public:
    char pad0[0x194];
    float unk194;
    float GetAppliedFade();
};
// FUNCTION: 0x00695140
float CCObject::GetAppliedFade()
{
    return unk194;
}
