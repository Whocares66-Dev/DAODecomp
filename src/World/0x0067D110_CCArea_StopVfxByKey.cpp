struct PooledVfx {
    unsigned int handle;
    int key;
    unsigned char free;
    unsigned char pad[3];
};

class VfxManager {
public:
    static VfxManager* Get();
    void* Find(unsigned int handle);
};

class CCArea {
public:
    char pad0[0x6dc];
    PooledVfx* volatile first;
    PooledVfx* volatile last;
    static PooledVfx s_emptyPooledVfx;

    __forceinline unsigned int Size() { PooledVfx* f = first; return f == 0 ? 0 : (unsigned int)(last - f); }
    __forceinline PooledVfx* At(unsigned int i) {
        return (i < Size()) ? first + i : &s_emptyPooledVfx;
    }
    void StopVfxByKey(int key);
};

// FUNCTION: 0x0067D110
void CCArea::StopVfxByKey(int key)
{
    for (unsigned int i = 0; i < Size(); ++i) {
        if (At(i)->key == key) {
            int* obj = (int*)VfxManager::Get()->Find(At(i)->handle);
            if (obj != 0) {
                (*(void (__thiscall**)(void*, int))(*(int*)obj + 0x134))(obj, 0);
            }
            At(i)->free = 1;
            At(i)->key = -1;
            return;
        }
    }
}
