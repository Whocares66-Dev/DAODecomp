template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public: GASObject(int*, int) throw(); int pad[7];
};
class GASEnvironment;
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);
void __fastcall FUN_00980C30(int*, void*, unsigned char);
template<class T, class E> class GASPrototype : public T {
public:
    virtual ~GASPrototype() throw() {}
    GASPrototype(int*, int) throw();
    int unk30[3], unk3C[3], unk48;
};
// Initializes the prototype's two state fields.
// FUNCTION: 0x0099DC30 GASPrototype<GASObject,GASEnvironment>::GASPrototype<GASObject,GASEnvironment>
template<class T, class E> GASPrototype<T,E>::GASPrototype(int* a, int b) throw() : T(a,b) {
    ((void (__thiscall *)(char*, void*, unsigned char))FUN_00980BA0)((char*)unk30, 0, 2);
    ((void (__thiscall *)(int*, unsigned char))FUN_00980C30)(unk30, 1);
    ((void (__thiscall *)(char*, void*, unsigned char))FUN_00980BA0)((char*)unk3C, 0, 2);
    ((void (__thiscall *)(int*, unsigned char))FUN_00980C30)(unk3C, 1);
    unk48 = 0;
}
template GASPrototype<GASObject,GASEnvironment>::GASPrototype(int*,int);

