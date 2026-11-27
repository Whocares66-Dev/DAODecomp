#include "CResGFF.h"
#include "Gff4/BlockRef.h"
#include "CGameEffect.h"
#include "EffectList.h"

// FUNCTION: 0x00A64B10
void EffectList::ReadFromSave(void* resGffArg, void* parentStructArg, void* blockRefArg)
{
    CResGFF* resGff = (CResGFF*)resGffArg;
    unsigned int* parentStruct = (unsigned int*)parentStructArg;
    Gff4::BlockRef* blockRef = (Gff4::BlockRef*)blockRefArg;
    char list[20];
    unsigned elem;
    Gff4::BlockRef emptyBlock;
    CGameEffect* effect;
    if (blockRef->block != 0) {
        Gff4::BlockRef listBlock;
        blockRef->GetStructListField(&listBlock, 0x40ef);
        if (listBlock.block != 0) {
            unsigned int count = listBlock.GetListCount();
            unsigned int index = 0;
            if (index < count) {
                do {
                    effect = new CGameEffect(0);
                    if (effect != 0) {
                        Gff4::BlockRef elementBlock;
                        listBlock.GetStructListElement(&elementBlock, index);
                        if (elementBlock.block != 0) {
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
        if (resGff->GetList(list, parentStruct, "EffectList") != 0) {
            unsigned int index = 0;
            if (index < resGff->GetListCount(list)) {
                do {
                    resGff->GetListElement(&elem, list, index);
                    effect = new CGameEffect(0);
                    emptyBlock.block = 0;
                    emptyBlock.unk4 = 0;
                    emptyBlock.offset = 0;
                    effect->ReadFromSave(resGff, (unsigned int)&elem, &emptyBlock);
                    AddEffect(effect);
                    index = index + 1;
                } while (index < resGff->GetListCount(list));
            }
        }
    }
}
