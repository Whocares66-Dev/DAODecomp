namespace EC { class WorldTimer { public: int SecondsToDayMilliseconds(float seconds); char pad0[0x50]; int secondsPerDay; }; }
__forceinline float Wrap(float seconds, float perDay) {
    while (seconds >= perDay) seconds -= perDay;
    return seconds;
}
// FUNCTION: 0x00A35CF0
int EC::WorldTimer::SecondsToDayMilliseconds(float seconds) {
    if (seconds < 0.0f) return 0;
    float perDay = (float)secondsPerDay;
    if (perDay > seconds) return (int)(seconds * 1000.0);
    return (int)(Wrap(seconds, perDay) * 1000.0);
}
