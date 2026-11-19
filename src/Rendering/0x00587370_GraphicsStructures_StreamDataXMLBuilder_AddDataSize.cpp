// Candidate for 0x00587370 GraphicsStructures::StreamDataXMLBuilder::AddDataSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    int pad0[0x3C / 4];
    int dataSize;
    void AddDataSize(int bytes);
};
}

// FUNCTION: 0x00587370
void GraphicsStructures::StreamDataXMLBuilder::AddDataSize(int bytes)
{
    dataSize += bytes;
}
