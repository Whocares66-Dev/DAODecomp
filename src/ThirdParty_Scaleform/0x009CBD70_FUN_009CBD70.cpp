// Quantizes elapsed time to an interval bounded by the requested duration.
// FUNCTION: 0x009CBD70
float __fastcall FUN_009CBD70(int* self, void*, float time, float duration)
{
    int interval;
    if (self[11] < duration * 1000.0 / 10.0)
        interval = (int)(duration * 1000.0 / 10.0);
    else
        interval = self[11];
    if (!interval) return 0.0f;
    int value = (int)((time - *(float*)(self + 12)) * 1000.0 + interval);
    return (float)((value / interval) * interval) * 0.0010000000474974513;
}
