// Candidate for 0x0074BB10 CCPlaceable::SetFacingAngle.

class CCPlaceable {
public:
    int pad0[0x6dc / 4];
    float targetFacing;
    unsigned char turning;
    void SetFacingAngle(float angle);
};

// FUNCTION: 0x0074BB10
void CCPlaceable::SetFacingAngle(float angle)
{
    turning = 1;
    targetFacing = angle;
}
