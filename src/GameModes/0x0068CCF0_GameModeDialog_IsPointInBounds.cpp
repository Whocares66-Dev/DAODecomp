// Candidate for 0x0068CCF0 GameModeDialog::IsPointInBounds. Check: python tools/daocheck.py <this file>

class GameModeDialog {
public:
    int pad0[0x2d0 / 4];
    float boundsMinX;
    float boundsMinY;
    float boundsMinZ;
    float boundsMinW;
    float boundsMaxX;
    float boundsMaxY;
    float boundsMaxZ;
    float boundsMaxW;
    int IsPointInBounds(float* xy);
};

// FUNCTION: 0x0068CCF0
int GameModeDialog::IsPointInBounds(float* xy)
{
    if (boundsMinX < xy[0] && xy[0] < boundsMaxX && boundsMinY < xy[1] && xy[1] < boundsMaxY) {
        return 1;
    }
    return 0;
}
