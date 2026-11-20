namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* At(int index);
    int Count() const { return (int)(end - begin) >> 2; }
    int unk0;
    T* begin;
    T* end;
};
}

namespace GraphicsStructures {

class CrustHookMap {
public:
    void** FindSlot(unsigned int hookId);
};

class Object {
public:
    void* FindCrustHookNode(int hookId);
private:
    int pad0[0x26c / 4];
    CrustHookMap* crustMap;
};

}

// FUNCTION: 0x00547D20
void* GraphicsStructures::Object::FindCrustHookNode(int hookId)
{
    if (crustMap != 0) {
        void** slot = crustMap->FindSlot(hookId);
        ECBase::ECDynArray<void*>* arr = (ECBase::ECDynArray<void*>*)*slot;
        if (arr != 0 && arr->begin != 0 && (unsigned)(arr->end - arr->begin) > 0) {
            void** elem = arr->At(0);
            return *elem;
        }
    }
    return 0;
}


