namespace std {
template<class T> struct _Tree_iterator { int pad[2]; };
template<class I, class B> struct pair {
    pair();
    I first;
    B second;
};
template<class T> struct list {
    void clear() throw();
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42(int arg);
};
}

namespace ECBase {
struct ECList {
    void* GetNext_0xC(void* iterator);
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x24];
    std::list<GraphicsStructures::Object*> objects;
    void DetachAllObjects();
};
}

struct Stub {
    void* ListFrontOrDefault(void* out);
};

// FUNCTION: 0x00538C00
void Graphics::ISceneInstance::DetachAllObjects()
{
    {
        std::pair<std::_Tree_iterator<int>, bool> local;
        GraphicsStructures::Object* obj;
        void** puVar2 = (void**)((Stub*)&this->objects)->ListFrontOrDefault(&local);
        obj = *(GraphicsStructures::Object**)puVar2;
        if (obj != 0) {
            do {
                obj->Slot42(0);
                puVar2 = (void**)((ECBase::ECList*)&this->objects)->GetNext_0xC(&local);
                obj = *(GraphicsStructures::Object**)puVar2;
            } while (obj != 0);
        }
    }
    this->objects.clear();
}
