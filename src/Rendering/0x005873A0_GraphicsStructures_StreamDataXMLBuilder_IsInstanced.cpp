namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    char pad0[0x58];
    bool unk58;
    bool IsInstanced();
};
}
// FUNCTION: 0x005873A0
bool GraphicsStructures::StreamDataXMLBuilder::IsInstanced()
{
    return unk58;
}
