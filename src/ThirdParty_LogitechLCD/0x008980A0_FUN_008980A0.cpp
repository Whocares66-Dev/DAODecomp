#include <intrin.h>
#include <memory>
void *operator_new(unsigned int size);

void operator_delete(void *);
__forceinline void operator delete(void *p) throw()
{
    if (p)
        operator_delete(p);
}
class CLCDBase
{
  public:
    virtual void v0();
    virtual void ReturnZero();
    virtual void v2();
    virtual void SetOrigin(int x, int y);
    virtual void v4();
    virtual void v5();
    virtual void SetSize(int w, int h);
};

class CLCDBitmap : public CLCDBase
{
  public:
    CLCDBitmap();
    char pad[0x3c - 4];
};

__forceinline void *operator new(unsigned int, CLCDBitmap *p)
{
    return p;
}
class CLCDCollection
{
  public:
    void AddObject(CLCDBase *obj);
    CLCDBitmap *FUN_008980A0(int w, int h);
};

// Creates a CLCDBitmap of the given size at origin 0,0 and adds it to the
// collection.
// FUNCTION: 0x008980A0
CLCDBitmap *CLCDCollection::FUN_008980A0(int w, int h)
{
    CLCDBitmap *bmp;
    {
        std::auto_ptr<char> storage((char *)operator_new(sizeof(CLCDBitmap)));
        _ReadWriteBarrier();
        bmp = new ((CLCDBitmap *)storage.get()) CLCDBitmap();
        storage.release();
    }
    _ReadWriteBarrier();
    bmp->ReturnZero();
    bmp->SetOrigin(0, 0);
    bmp->SetSize(w, h);
    AddObject(bmp);
    return bmp;
}
