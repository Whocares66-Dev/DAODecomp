struct Unnamed0091FE90 {
    int a0, a4, a8; unsigned char aC; char padD[3];
    int a10, a14, a18; unsigned char a1C; char pad1D[3];
    int a20, a24, a28; unsigned char a2C; char pad2D[3];
    int a30, a34, a38; unsigned char a3C; char pad3D[3];
    int a40, a44, a48; unsigned char a4C; char pad4D[3];
    unsigned char a50;
    Unnamed0091FE90* FUN_0091FE90(const Unnamed0091FE90& other);
};
// Copies five groups of fields and the final byte.
// FUNCTION: 0x0091FE90
Unnamed0091FE90* Unnamed0091FE90::FUN_0091FE90(const Unnamed0091FE90& o) {
    a0=o.a0; a4=o.a4; a8=o.a8; aC=o.aC;
    a10=o.a10; a14=o.a14; a18=o.a18; a1C=o.a1C;
    a20=o.a20; a24=o.a24; a28=o.a28; a2C=o.a2C;
    a30=o.a30; a34=o.a34; a38=o.a38; a3C=o.a3C;
    a40=o.a40; a44=o.a44; a48=o.a48; a4C=o.a4C;
    a50=o.a50; return this;
}
