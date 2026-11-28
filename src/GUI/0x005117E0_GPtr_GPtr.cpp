#include <windows.h>

class GRefCountBase
{
  public:
    virtual ~GRefCountBase();
    LONG refCount;
    void Release()
    {
        if (InterlockedExchangeAdd(&refCount, -1) - 1 == 0)
        {
            delete this;
        }
    }
};

template <class T> class GPtr
{
  public:
    ~GPtr();
    T *pObject;
};

// FUNCTION: 0x005117E0
template <> GPtr<GRefCountBase>::~GPtr()
{
    if (pObject)
    {
        pObject->Release();
    }
}
