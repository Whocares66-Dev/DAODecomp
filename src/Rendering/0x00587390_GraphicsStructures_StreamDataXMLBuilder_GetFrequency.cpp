namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x54];
    int unk54;
    int GetFrequency();
};
}
// FUNCTION: 0x00587390
int GraphicsStructures::StreamDataXMLBuilder::GetFrequency()
{
    return unk54;
}
