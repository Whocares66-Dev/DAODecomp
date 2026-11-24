#pragma once
// Math::SineEase: an empty class (the easing curve member of Camera::VectorEase at +0x59); EaseVector 0x0076EE60 is a
// thiscall (ret 0x10) writing from + (to - from) * ((sin(t*pi - pi/2) + 1) / 2) into out.
namespace Math {
class SineEase {
public:
    void* EaseVector(void* out, void* from, void* to, float t);
};
}
