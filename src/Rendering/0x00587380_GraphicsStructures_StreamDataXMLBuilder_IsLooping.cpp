namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x50];
    bool unk50;
    bool IsLooping();
};
}
// FUNCTION: 0x00587380
bool GraphicsStructures::StreamDataXMLBuilder::IsLooping()
{
    return unk50;
}
