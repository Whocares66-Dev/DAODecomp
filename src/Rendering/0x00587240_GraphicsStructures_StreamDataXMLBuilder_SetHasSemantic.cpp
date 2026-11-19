namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x19];
    bool unk19;
    void SetHasSemantic();
};
}
// FUNCTION: 0x00587240
void GraphicsStructures::StreamDataXMLBuilder::SetHasSemantic()
{
    unk19 = true;
}
