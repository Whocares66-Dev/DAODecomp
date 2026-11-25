#include "VC8VectorAccess.h"
#include "Gff4/BlockRef.h"
#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x007AFBF0 PartyTactics::Load.

#include "SmartData/IAttribute.h"





class PartyTacticEntry;





typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;


// FUNCTION: 0x007AFBF0
void PartyTactics::Load(Gff4::BlockRef* root)
{
    if (root->block != 0) {
        Gff4::BlockRef a = root->GetStructField(0x41b6);
        if (a.block != 0) {
            {
                int zero = 0;
                enabled.Set(a.GetUInt8(0x41b7, (unsigned char*)&zero) != 0);
            }
            if (a.HasField(0x41c0)) {
                {
                    unsigned char def = (unsigned char)dirty.Get();
                    dirty.Set(a.GetUInt8(0x41c0, &def) != 0); }

                {

                    unsigned char def = (unsigned char)presetType.Get();

                    presetType.Set(a.GetUInt8(0x41c1, &def)); }

                {

                    unsigned char def = (unsigned char)presetIndex.Get();

                    presetIndex.Set(a.GetUInt8(0x41c2, &def)); }


                Gff4::BlockRef L;
                a.GetStructFieldRef(&L, 0x41c3);
                if (L.block != 0) {
                    unsigned int count = L.GetListCount();
                    ECBase::ECDynArray<IntAttr>* ids =
                        presetIdList.GetValueAddress();
                    ids->Resize(count);
                    unsigned int i = 0;
                    if (count > 0) {
                    do {
                        (*ids)[i].Set(L.GetListElementByte(i));
                    } while (++i < count);
                    }
                }


                Gff4::BlockRef list;
                a.GetStructListField(&list, 0x41c4);
                if (list.block != 0) {
                    unsigned int cnt = (VC8VectorFirst(customPresets) == 0) ? 0 : (unsigned int)(VC8VectorLast(customPresets) - VC8VectorFirst(customPresets));
                    unsigned int lc = list.GetListCount();
                    if (cnt < lc) {
                        cnt = (VC8VectorFirst(customPresets) == 0) ? 0 : (unsigned int)(VC8VectorLast(customPresets) - VC8VectorFirst(customPresets));
                    } else {
                        cnt = list.GetListCount();
                    }
                    unsigned int k = 0;
                    if (cnt > 0) {
                        do {

                            Gff4::BlockRef tmp;
                            list.GetStructListElement(&tmp, k);
                            if (tmp.block != 0) {
                                ReadEntriesFromSave(&tmp, &customPresets[k]);
                            }
                        } while (++k < cnt);
                    }
                }
            }
            ReadEntriesFromSave(&a, tacticsList.GetValueAddress());
        }
    }
}









