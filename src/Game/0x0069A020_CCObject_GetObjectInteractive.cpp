class CCObject {
public:
    char pad0[0x42c];
    bool unk42C;
    bool GetObjectInteractive();
};
// FUNCTION: 0x0069A020
bool CCObject::GetObjectInteractive()
{
    return unk42C;
}
