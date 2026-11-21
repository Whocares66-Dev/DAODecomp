namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    Gff4::BlockRef GetStructListField(unsigned int id);
    unsigned int GetListCount();
    Gff4::BlockRef GetStructListElement(unsigned int index);
};
}

class CResGFF {
public:
    int GetList(void* outList, unsigned int* structHandle, const char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, unsigned int* list, unsigned int index);
};

class CGameEffect {
public:
    char pad[0x78];
    CGameEffect(int flag);
    virtual ~CGameEffect();
    void ReadFromSave(CResGFF* resGff, unsigned int* parentStruct, Gff4::BlockRef* blockRef);
};

class EffectList {
public:
    void ReadFromSave(CResGFF* resGff, unsigned int* parentStruct, Gff4::BlockRef* blockRef);
    void AddEffect(CGameEffect* effect);

    CGameEffect* topAnimationEffect;
    std::vector<CGameEffect*> effects;
};

// FUNCTION: 0x00A64B10
void EffectList::ReadFromSave(CResGFF* resGff, unsigned int* parentStruct, Gff4::BlockRef* blockRef)
{
    char list[20];
    unsigned elem;
    Gff4::BlockRef emptyBlock;
    CGameEffect* effect;
    if (*(int*)blockRef != 0) {
        Gff4::BlockRef listBlock = blockRef->GetStructListField(0x40ef);
        if (listBlock.a != 0) {
            unsigned int count = listBlock.GetListCount();
            unsigned int index = 0;
            if (index < count) {
                do {
                    effect = new CGameEffect(0);
                    if (effect != 0) {
                        Gff4::BlockRef elementBlock = listBlock.GetStructListElement(index);
                        if (elementBlock.a != 0) {
                            effect->ReadFromSave(0, 0, &elementBlock);
                            AddEffect(effect);
                        } else {
                            delete effect;
                        }
                    }
                    index = index + 1;
                } while (index < count);
            }
        }
    }
    else {
        if (resGff->GetList(list, (unsigned int*)parentStruct, "EffectList") != 0) {
            unsigned int index = 0;
            if (index < resGff->GetListCount(list)) {
                do {
                    resGff->GetListElement(&elem, (unsigned int*)list, index);
                    effect = new CGameEffect(0);
                    emptyBlock.a = 0;
                    emptyBlock.pad[0] = 0;
                    emptyBlock.pad[1] = 0;
                    effect->ReadFromSave(resGff, &elem, &emptyBlock);
                    AddEffect(effect);
                    index = index + 1;
                } while (index < resGff->GetListCount(list));
            }
        }
    }
}
