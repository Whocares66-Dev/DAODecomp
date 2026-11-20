struct ScaleformValue {
    float value;
    float squaredQuarter;
    void FUN_009D5810(float value);
};

// Stores the input and its squared quarter-scale.
// FUNCTION: 0x009D5810
void ScaleformValue::FUN_009D5810(float value) {
    this->value = value;
    float scaled = value * 0.25;
    this->squaredQuarter = scaled * scaled;
}
