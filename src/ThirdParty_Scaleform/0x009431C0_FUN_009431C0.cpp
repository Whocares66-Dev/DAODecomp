// Sets a signed 16-bit value and its negative-state flag.
class ScaleformValue {
public:
    unsigned short unk00, value, unk04, flags;
    void FUN_009431C0(int value);
};

// FUNCTION: 0x009431C0
void ScaleformValue::FUN_009431C0(int value)
{
    if (value >= 0) {
        flags &= 0xffbf;
        this->value = (unsigned short)value;
    } else {
        flags |= 0x40;
        this->value = (unsigned short)-value;
    }
}
