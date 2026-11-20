// Candidate for 0x00A0E350 FUN_00A0E350
struct FxTicker;
void FUN_00A0E020(FxTicker* self, int arg);

struct FxTicker {
    char pad0[0x2c];
    void (*callback)(float);
    float threshold;
    int counter;
    float divisor;
    float current;
    float last;
    FxTicker* FUN_00A0E350(int arg);
};

// Calls the base update, then advances a counter by 4 and fires the callback when enough time has passed.
// FUNCTION: 0x00A0E350
FxTicker* FxTicker::FUN_00A0E350(int arg)
{
    FUN_00A0E020(this, arg);
    if (callback) {
        counter += 4;
        float t = (float)counter / divisor;
        current = t;
        if (t - last >= threshold) {
            callback(t);
            last = current;
        }
    }
    return this;
}
