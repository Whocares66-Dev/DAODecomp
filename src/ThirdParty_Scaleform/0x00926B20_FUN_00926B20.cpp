struct Param { int a,b,c,d; };
struct Obj { void FUN_00926AF0(Param*); Obj* FUN_00926B20(); };
// Registers a set of keyboard mappings.
// FUNCTION: 0x00926B20
Obj* Obj::FUN_00926B20() {
 Param p;
 p.a=2; p.b=16; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=3; p.b=16; p.c=0; p.d=1; FUN_00926AF0(&p);
 p.a=6; p.b=38; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=7; p.b=40; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=4; p.b=37; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=5; p.b=39; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=8; p.b=33; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=9; p.b=34; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=10; p.b=36; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=11; p.b=35; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=12; p.b=33; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=13; p.b=34; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=14; p.b=36; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=15; p.b=35; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=16; p.b=8; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=17; p.b=46; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=18; p.b=13; p.c=0; p.d=0; FUN_00926AF0(&p);
 p.a=19; p.b=67; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=19; p.b=45; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=20; p.b=86; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=20; p.b=45; p.c=1; p.d=0; FUN_00926AF0(&p);
 p.a=21; p.b=88; p.c=2; p.d=0; FUN_00926AF0(&p);
 p.a=21; p.b=46; p.c=1; p.d=0; FUN_00926AF0(&p);
 p.a=22; p.b=65; p.c=2; p.d=0; FUN_00926AF0(&p);
 return this;
}
