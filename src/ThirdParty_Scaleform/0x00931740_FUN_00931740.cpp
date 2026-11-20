
class GASFnCall;
template<class T> class GFxLogBase {
public:
    virtual ~GFxLogBase() {}
};
class GASFnCallSub {
public:
    void FUN_00980BF0();
    ~GASFnCallSub() throw() { FUN_00980BF0(); }
};
class GASFnCall : public GFxLogBase<GASFnCall> {
public:
    int pad[2];
    GASFnCallSub sub;
    virtual ~GASFnCall();
};
// Destroys the member at offset 0xC and restores the base vtable.
// FUNCTION: 0x00931740
GASFnCall::~GASFnCall() {}

