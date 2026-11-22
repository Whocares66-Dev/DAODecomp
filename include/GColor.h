#pragma once

#include <math.h>

class GColor {
public:
    void Format(char* buffer) const;
    void SetHSV(int hue, int saturation, int value);
    void SetHSV(float hue, float saturation, float value);
    void GetHSV(int*, int*, int*) const;
    static void __stdcall ConvertHSIToRGB(double, double, double, double*, double*, double*);
    static GColor __stdcall Blend(GColor a, GColor b, float t);
    void GetHSV(float*, float*, float*) const;
    void SetHSI(float, float, float);
    static void __stdcall ConvertRGBToHSI(double, double, double, double*, double*, double*);
    void SetHSI(int hue, int saturation, int intensity);
    void GetHSI(float* hue, float* saturation, float* intensity) const;
    void GetHSI(int* hue, int* saturation, int* intensity) const;
    union { unsigned int value; struct { unsigned char red, green, blue, alpha; }; };
};
