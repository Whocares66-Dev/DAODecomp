// Candidate for 0x00587220 GraphicsStructures::StreamDataXMLBuilder::ClearFullPrecisionPositions. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    static bool s_fullPrecisionPositions;
    static void ClearFullPrecisionPositions();
};
}

bool GraphicsStructures::StreamDataXMLBuilder::s_fullPrecisionPositions;

// FUNCTION: 0x00587220
void GraphicsStructures::StreamDataXMLBuilder::ClearFullPrecisionPositions()
{
    s_fullPrecisionPositions = false;
}
