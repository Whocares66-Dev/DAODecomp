struct Entry;
struct Value { unsigned char type; int pad1, pad2, pad3; void FUN_00983360(); };
struct State { char pad[0xd8]; Entry** entries; unsigned count; int FUN_009391B0(unsigned*); void FUN_0093A830(unsigned*, Value*); void FUN_0093A890(unsigned*); };
// Processes an argument against the last entry when the preliminary lookup fails.
// FUNCTION: 0x0093A890
void State::FUN_0093A890(unsigned* arg)
{
    if (count && entries[count - 1]) {
        if (!FUN_009391B0(arg)) {
            Value value;
            value.type = 0;
            FUN_0093A830(arg, &value);
            if (value.type >= 5) value.FUN_00983360();
        }
    }
}
