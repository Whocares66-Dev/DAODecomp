namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x50];
    bool unk50;
    void SetLooping();
};
}
// FUNCTION: 0x00587270
void GraphicsStructures::StreamDataXMLBuilder::SetLooping()
{
    unk50 = true;
}
