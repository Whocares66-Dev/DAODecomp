struct Inner { void FUN_00913210(unsigned short, int, int, int, int); };
struct FUN_00918390_Type { int a; int b; float c,d,e,f,g; int h,i; Inner inner; FUN_00918390_Type& operator=(const FUN_00918390_Type&); };
// FUNCTION: 0x00918390
FUN_00918390_Type& FUN_00918390_Type::operator=(const FUN_00918390_Type& other)
{
    a = other.a; b = other.b;
    float t1 = other.d; float t2 = other.e; float t3 = other.f;
    c = other.c; d = t1; e = t2; f = t3; g = other.g;
    h = other.h; i = other.i;
    inner.FUN_00913210(*(unsigned short*)((char*)&other+0x30), *(int*)((char*)&other+0x24), *(int*)((char*)&other+0x2c), *(int*)((char*)&other+0x28), *(int*)((char*)&other+0x34));
    return *this;
}
