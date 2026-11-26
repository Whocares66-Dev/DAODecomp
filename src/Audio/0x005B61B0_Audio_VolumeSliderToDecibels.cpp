class Audio {
public:
    float DecibelsToGain(float decibels);
    static float __stdcall VolumeSliderToDecibels(float slider);
};

// FUNCTION: 0x005B61B0
float __stdcall Audio::VolumeSliderToDecibels(float slider)
{
    static float s_fullVolumeSliderThreshold = 9.99f;
    float result = -60.0f;
    if (s_fullVolumeSliderThreshold < slider) {
        result = 0.0f;
    } else {
        if (slider > 0.01f) {
            result = (float)((10.0 - slider) * -3.0);
        }
    }
    return result;
}
