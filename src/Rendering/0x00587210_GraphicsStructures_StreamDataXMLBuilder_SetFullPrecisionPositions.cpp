// Candidate for 0x00587210 GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionPositions. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    static bool s_fullPrecisionPositions;
    static void SetFullPrecisionPositions(bool enabled);
};
}

bool GraphicsStructures::StreamDataXMLBuilder::s_fullPrecisionPositions;

// FUNCTION: 0x00587210
void GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionPositions(bool enabled)
{
    s_fullPrecisionPositions = enabled;
}
