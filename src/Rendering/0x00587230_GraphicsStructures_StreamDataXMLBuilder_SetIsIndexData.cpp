namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x18];
    bool unk18;
    void SetIsIndexData();
};
}
// FUNCTION: 0x00587230
void GraphicsStructures::StreamDataXMLBuilder::SetIsIndexData()
{
    unk18 = true;
}
