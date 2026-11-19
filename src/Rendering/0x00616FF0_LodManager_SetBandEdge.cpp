// Candidate for 0x00616FF0 LodManager::SetBandEdge.

class LodManager {
public:
    int pad0[0x17];      // 0x00..0x5b
    float bandData[45];  // 0x5c: three bands of 15 floats each (stride 0x3c)
    void SetBandEdge(unsigned int band, float edge, float far);
};

// FUNCTION: 0x00616FF0
void LodManager::SetBandEdge(unsigned int band, float edge, float far)
{
    if (band <= 2) {
        bandData[band * 15] = edge;
        bandData[band * 15 + 1] = edge + 0.5;
        bandData[band * 15 + 2] = far;
    }
}
