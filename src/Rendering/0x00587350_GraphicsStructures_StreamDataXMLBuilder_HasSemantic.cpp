namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x19];
    bool unk19;
    bool HasSemantic();
};
}
// FUNCTION: 0x00587350
bool GraphicsStructures::StreamDataXMLBuilder::HasSemantic()
{
    return unk19;
}
