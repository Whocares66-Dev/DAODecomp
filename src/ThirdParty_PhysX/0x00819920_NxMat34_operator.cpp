#include <string.h>
struct NxMat34 {
    float m[9];
    float t[3];
    NxMat34& operator=(const NxMat34& src);
};

// FUNCTION: 0x00819920
NxMat34& NxMat34::operator=(const NxMat34& src) {
    memcpy(m, src.m, 36);
    t[0] = src.t[0];
    t[1] = src.t[1];
    t[2] = src.t[2];
    return *this;
}
