namespace std {

template<class T> class vector { public: unsigned int size(); };
class wstring {
public:
    int pad0[7];
    wstring(const wchar_t* s);
    ~wstring();
};

}

namespace ECBase {

class ECString {
public:
    int pad0[7];
    bool operator!=(ECString* other);
};

template<class T>
class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    void* VectorAtOrEmpty(unsigned int index);
    unsigned int size();
    void* operator=(void* other);
};

}

class Core { public: template<class T> T* VectorAtOrEmpty(unsigned int index); };

namespace GraphicsStructures {

class GraphicsStructuresManager {
public:
    virtual void* vf0();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* vf7();
    virtual void* vf8();
    virtual void* vf9();
    virtual void* vfA();
    virtual void* Lookup(void* names, std::wstring* key, int a, int b, int c);
    static GraphicsStructuresManager* Get();
};

}

namespace GUI {

class PartModel {
public:
    virtual ~PartModel();
};

class ComposeMorphTask {
public:
    static void ReloadPartModel(void* model, void* newPartNames, void* storedPartNames);
};

// FUNCTION: 0x00800670
void ComposeMorphTask::ReloadPartModel(void* model, void* newPartNames, void* storedPartNames)
{
    bool changed = false;
    if (*(int*)model != 0) {
        unsigned int storedCount;
        if (((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->begin == 0) {
            storedCount = 0;
        } else {
            storedCount = ((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->end - ((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->begin;
        }
        unsigned int freshCount;
        if (((ECBase::ECDynArray<ECBase::ECString>*)newPartNames)->begin == 0) {
            freshCount = 0;
        } else {
            freshCount = ((ECBase::ECDynArray<ECBase::ECString>*)newPartNames)->end - ((ECBase::ECDynArray<ECBase::ECString>*)newPartNames)->begin;
        }
        if (storedCount == freshCount) {
            unsigned int index = 0;
            if (((std::vector<std::wstring>*)newPartNames)->size() > 0) {
                do {
                    if (((ECBase::ECString*)((Core*)newPartNames)->VectorAtOrEmpty<std::wstring>(index))->operator!=((ECBase::ECString*)((Core*)storedPartNames)->VectorAtOrEmpty<std::wstring>(index))) {
                        changed = true;
                        break;
                    }
                    index = index + 1;
                } while (index < ((std::vector<std::wstring>*)newPartNames)->size());
            }
        } else {
            changed = true;
        }
    } else {
        changed = true;
    }
    GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    if (changed) {
        delete *(PartModel**)model;
        {
        std::wstring name(L"");
        void* r = mgr->Lookup(newPartNames, &name, -1, -1, 0);
        *(int*)model = r ? (int)r - 8 : 0;
        }
        ((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->operator=(newPartNames);
    }
}

}
