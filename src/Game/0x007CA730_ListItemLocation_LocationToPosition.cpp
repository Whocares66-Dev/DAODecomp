class ListItemLocation {
public:
    int pad0[0x10];
    void* LocationToPosition(void* outPosition, void* location);
};

// FUNCTION: 0x007CA730
void* ListItemLocation::LocationToPosition(void* outPosition, void* location)
{
    unsigned int* loc = (unsigned int*)location;
    float* __restrict out = (float*)outPosition;
    out[0] = (float)loc[0];
    location = (void*)loc[1];
    out[1] = (float)(unsigned int)location;
    out[2] = 0.0f;
    return outPosition;
}
