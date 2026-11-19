class Resource {
public:
    char pad0[0x38];
    unsigned short unk38;
    void AddReference();
};
// FUNCTION: 0x004BE8D0
void Resource::AddReference()
{
    unk38 += 1;
}
