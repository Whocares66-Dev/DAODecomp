// best attempt, score 4 (0 = match), Claude Haiku 5.5: Bytes match (0 bytes
// differ) with a function-local `static Vector3 s_vector2;` whose inline ctor
// x(0),y(0),z(0) gives the fldz/fst body. Only remaining issue is a reference
// name: the compiler's own guard variable (?1??Zero@Vector3@@SAPAXXZ@4HA, the
// $S1 thread-safe-init guard) is at 0xC2C034, which the address library calls
// Vector3::Zero::s_guard2. NAME: 0x004D4F10 Vector3::Zero::s_guard2 cannot be
// declared truthfully because that address is the compiler-generated
// static-init guard for the local static, not a user-declared variable.
// Candidate for 0x004D4F10 Vector3::Zero. Check: python tools/daocheck.py <this
// file>

class Vector3
{
  public:
    float x;
    float y;
    float z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
    static void *Zero();
};

// FUNCTION: 0x004D4F10
void *Vector3::Zero()
{
    static Vector3 s_vector2;
    return &s_vector2;
}
