class GFxMovieRoot { public: int pad0[0x8F4 / 4]; char pad4[3]; unsigned char backgroundAlpha; void SetBackgroundAlpha(float); };
// FUNCTION: 0x0095B1C0
void GFxMovieRoot::SetBackgroundAlpha(float alpha)
{
    unsigned char value = (unsigned char)(int)(double)(alpha * 255.0);
    if (value >= 255) value = (unsigned char)(value | 0xff);
    backgroundAlpha = value;
}
