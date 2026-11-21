// GASValue appears in GASActionBuffer::Execute's RTTI signature. Its tagged
// values are passed as this by the callers of this string-conversion wrapper.
class GASEnvironment;
class GASValue {
public:
    int* FUN_009835B0(int* out, GASEnvironment* env, int precision, bool flag) const;
    int* FUN_00983980(int* out, GASEnvironment* env, int precision) const;
};

// Converts the tagged value to a string with a zero flag and returns the output.
// FUNCTION: 0x00983980
int* GASValue::FUN_00983980(int* out, GASEnvironment* env, int precision) const
{
    FUN_009835B0(out, env, precision, false);
    return out;
}
