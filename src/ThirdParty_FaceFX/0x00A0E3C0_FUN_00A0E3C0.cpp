struct FxTicker;
void FUN_00A0E0F0(FxTicker* self, int arg);
struct FxTicker {
    char pad0[0x2c];
    void (*callback)(float);
    float threshold;
    int counter;
    float divisor;
    float current;
    float last;
    FxTicker* FUN_00A0E3C0(int arg);
};
// Updates the counter and calls the callback when the elapsed value reaches the threshold.
// FUNCTION: 0x00A0E3C0
FxTicker* FxTicker::FUN_00A0E3C0(int arg) {
    FUN_00A0E0F0(this, arg);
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
