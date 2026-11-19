namespace Destroyer {

class AbilityInstance {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ~AbilityInstance() {}
};

template <class T>
class DestroyerHelper {
public:
    virtual void Destroy();
    T* instance;
};

// FUNCTION: 0x0062A100
template <class T>
void DestroyerHelper<T>::Destroy()
{
    delete instance;
}

}

template class Destroyer::DestroyerHelper<Destroyer::AbilityInstance>;
