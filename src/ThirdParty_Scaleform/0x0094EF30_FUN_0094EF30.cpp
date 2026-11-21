struct Color { unsigned int value; __forceinline Color(const Color &x) : value(x.value) {} };
class GFxMovieRoot { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual void vf60();
virtual void vf64();
virtual void vf68();
virtual void vf6C();
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80(Color);
__forceinline void SetColor(Color c) { vf80(c); }
virtual void vf84();
virtual float vf88();
int pad4[(0xae8-4)/4]; unsigned char unkAE8;
};
class GFxSetBackgroundColor {
public:
    char pad0[4];
    Color color;
    void FUN_0094EF30(int *arg);
};
// Sets the background color and opacity on the target when it is not already set.
// FUNCTION: 0x0094EF30
void GFxSetBackgroundColor::FUN_0094EF30(int *arg) {
    int flag = ((volatile int *)arg)[0x6a]; if (!flag) {
        GFxMovieRoot *p = ((GFxMovieRoot *(__thiscall *)(int *))(*(int **)arg)[16])(arg);
        if (!*(char *)((char *)p + 0xae8)) {
            float alpha = (float)(p->vf88() * 255.0);
            ((unsigned char *)&color)[3] = (unsigned char)(int)(alpha + 0.5);
            p->SetColor(color);
            *(char *)((char *)p + 0xae8) = 1;
        }
    }
}


