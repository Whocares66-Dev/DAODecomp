class Math {
public:
    static float __cdecl Clamp(float value, float maximum, float minimum);
};

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

// FUNCTION: 0x0079C2D0
float __cdecl Math::Clamp(float value, float maximum, float minimum) {
    return MINM(MAXM(value, minimum), maximum);
}
