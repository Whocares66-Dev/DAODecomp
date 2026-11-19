class CNetLayerInternal {
public:
    int unk0;
    int unk4;
    int unk8;
    int IsSocketOpen(int kind);
};

// FUNCTION: 0x00A408E0
int CNetLayerInternal::IsSocketOpen(int kind)
{
    if (kind != 1 || unk8 == -1)
        return 0;
    return 1;
}
