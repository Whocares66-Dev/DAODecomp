// Candidate for 0x0073D520 CCArea::GetGroundHeight.

class CCArea {
public:
    float GroundHeight(void* pos, void* found, void* outPoint);
    float GetGroundHeight(const float* position);
};

// FUNCTION: 0x0073D520
float CCArea::GetGroundHeight(const float* position)
{
    return GroundHeight((void*)position, (void*)0, (void*)0);
}
