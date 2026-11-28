struct FeslObject
{
    virtual ~FeslObject() throw();
};
struct FeslList
{
    int unk0, unk4, unk8;
};
void __fastcall FUN_00420D60(FeslList *) throw();
struct Holder
{
    void *begin;
    void *end;
    int unk8, unkC;
    void *inlineBuf;
    void FUN_0042ED10() throw();
    __forceinline ~Holder() throw()
    {
        FUN_0042ED10();
    }
};
// The destructor at 0x0042EFF0 restores these three interface tables.
extern const int PTR_FUN_00AE1B54, PTR_FUN_00AE1C00, PTR_FUN_00AE1A8C;
template <const int &Table> struct Interface;

template <> struct Interface<PTR_FUN_00AE1B54>
{
    __forceinline Interface() throw()
    {
    }
    virtual ~Interface() throw()
    {
    }
    virtual void vf04(void *, void *, unsigned) = 0;
    virtual void vf08(void *, const void *, unsigned, int) = 0;
    virtual int vf0C(void *) = 0;
    virtual void vf10(void *, unsigned, unsigned, int) = 0;
    virtual int vf14(void *) = 0;
    virtual void vf18(const void *, const void *, unsigned) = 0;
    virtual void vf1C(const void *, unsigned, unsigned) = 0;
    virtual void vf20(unsigned) = 0;
};

template <> struct Interface<PTR_FUN_00AE1C00>
{
    __forceinline Interface() throw()
    {
    }
    virtual ~Interface() throw()
    {
    }
    virtual void vf04Connected() = 0;
    virtual void vf08Disconnected() = 0;
    virtual void connectionError(int) = 0;
    virtual void received(void *) = 0;
};

template <> struct Interface<PTR_FUN_00AE1A8C>
{
    __forceinline Interface() throw()
    {
    }
    virtual ~Interface() throw()
    {
    }
    virtual void idle(unsigned) = 0;
};

struct TransactorImpl : Interface<PTR_FUN_00AE1B54>, Interface<PTR_FUN_00AE1C00>, Interface<PTR_FUN_00AE1A8C>
{
    virtual ~TransactorImpl() throw();
    virtual void vf04(void *, void *, unsigned);
    virtual void vf08(void *, const void *, unsigned, int);
    virtual int vf0C(void *);
    virtual void vf10(void *, unsigned, unsigned, int);
    virtual int vf14(void *);
    virtual void vf18(const void *, const void *, unsigned);
    virtual void vf1C(const void *, unsigned, unsigned);
    virtual void vf20(unsigned);
    virtual void Nonblock(void *, const void *, const void *, unsigned, int);
    virtual void vf04Connected();
    virtual void vf08Disconnected();
    virtual void connectionError(int);
    virtual void received(void *);
    virtual void idle(unsigned);

    int padC[8];
    Holder array;
    int pad40[(0x33c0 - 0x40) / 4];
    FeslObject *object;
    FeslList list;
};
// Deletes the owned object, clears the list, and destroys the transaction
// array.
// FUNCTION: 0x0042EFF0
TransactorImpl::~TransactorImpl() throw()
{
    delete object;
    object = 0;
    FUN_00420D60(&list);
}
