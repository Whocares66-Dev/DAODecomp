class CameraRigBehaviour;
extern CameraRigBehaviour* DAT_00C33AE4;
extern "C" void __cdecl _invalid_parameter_noinfo();
template<int N> class ChunkPool {
public:
    int unk0[0x44/4];
    void Release(unsigned int* value);
};
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void Clear(bool freeMemory);
    unsigned Size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned i) {
        if (i < Size()) return (*this)[i];
        return *(T*)&DAT_00C33AE4;
    }
};
}
class CameraRig {
public:
    int pad0[0xBC/4];
    ChunkPool<160> behaviourPool;
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    void ReleaseAllBehaviours();
};
// FUNCTION: 0x006C3D60
void CameraRig::ReleaseAllBehaviours()
{
    ECBase::ECDynArray<CameraRigBehaviour*>* arr = &behaviours;
    unsigned count = arr->Size();
    for (unsigned i=0; i<count; ++i) {
        behaviourPool.Release((unsigned int*)&arr->At(i));
    }
    ((ECBase::ECDynArray<unsigned int>*)arr)->Clear(false);
}
