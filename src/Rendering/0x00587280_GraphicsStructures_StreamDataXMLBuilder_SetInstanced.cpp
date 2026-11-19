namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x58];
    bool unk58;
    void SetInstanced();
};
}
// FUNCTION: 0x00587280
void GraphicsStructures::StreamDataXMLBuilder::SetInstanced()
{
    unk58 = true;
}
