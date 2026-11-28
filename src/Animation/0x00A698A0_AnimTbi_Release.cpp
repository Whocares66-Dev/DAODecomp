class WStringMapVoid
{
  public:
    void FUN_00A69820(void *key);
};

class AnimTbi
{
  public:
    int refCount;
    void *name;
    static WStringMapVoid s_cache;
    void Release();
};

// FUNCTION: 0x00A698A0
void AnimTbi::Release()
{
    refCount = refCount - 1;
    if (refCount == 0)
    {
        s_cache.FUN_00A69820(&name);
    }
}
