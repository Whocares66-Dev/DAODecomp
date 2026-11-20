template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); };
class GASDate : public GASObject { public: GASDate(int); void FUN_009C2C90(int); };
// FUNCTION: 0x009C2CF0
GASDate::GASDate(int arg) throw() : GASObject(0)
{
    FUN_009C2C90(arg);
}

