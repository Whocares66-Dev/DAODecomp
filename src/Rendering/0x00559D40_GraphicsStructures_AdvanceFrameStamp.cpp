// Candidate for 0x00559D40 GraphicsStructures::AdvanceFrameStamp. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
extern unsigned int s_frameStamp;
void AdvanceFrameStamp();
}

// FUNCTION: 0x00559D40
void GraphicsStructures::AdvanceFrameStamp()
{
    unsigned int v = (s_frameStamp + 1) & 0xffff;
    if (v == 0) {
        *(unsigned short*)&s_frameStamp = 1;
        return;
    }
    *(unsigned short*)&s_frameStamp = (unsigned short)v;
}
