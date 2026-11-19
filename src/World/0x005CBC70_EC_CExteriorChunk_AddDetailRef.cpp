namespace EC {
class CExteriorChunk {
public:
    int pad0[0x300 / 4];
    int detailRefs[64];
    void AddDetailRef(int detail);
};
}

// FUNCTION: 0x005CBC70
void EC::CExteriorChunk::AddDetailRef(int detail)
{
    if (detail != 1) {
        detailRefs[detail]++;
    }
}
