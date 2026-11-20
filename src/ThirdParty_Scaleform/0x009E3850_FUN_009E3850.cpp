struct ScaleformFloatAt8 { int pad[2]; float value; };

// Compares the float values stored at offset +8.
// FUNCTION: 0x009E3850
int FUN_009E3850(const ScaleformFloatAt8* a, const ScaleformFloatAt8* b)
{
    return a->value < b->value;
}
