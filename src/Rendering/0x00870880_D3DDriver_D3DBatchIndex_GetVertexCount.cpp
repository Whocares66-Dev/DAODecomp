namespace D3DDriver {
class D3DBatchIndex {
public:
    char pad0[0x78];
    int unk78;
    int GetVertexCount();
};
}
// FUNCTION: 0x00870880
int D3DDriver::D3DBatchIndex::GetVertexCount()
{
    return unk78;
}
