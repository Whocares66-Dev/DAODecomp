class GASStringObject {
public:
    int pad0[8];
    int* unk20;
    int vfunction2(int unused);
};

// FUNCTION: 0x009B41D0
int GASStringObject::vfunction2(int unused)
{
    return *unk20;
}
