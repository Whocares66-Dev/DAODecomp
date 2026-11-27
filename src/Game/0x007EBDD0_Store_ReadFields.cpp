#include "Store.h"
#include "CResGFF.h"
#include "ItemRepository.h"
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

template<> void std::vector<unsigned int>::push_back(const unsigned int& value);
template<> std::vector<unsigned int>::iterator std::vector<unsigned int>::insert(iterator where, const unsigned int& value);
template<> __declspec(noinline) ItemRepository** SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &this->value;
}

static __forceinline void AppendOnlyBuy(ECBase::ECDynArray<unsigned int>& vec, unsigned int val, unsigned int& value, unsigned int*& where)
{
    unsigned int* first = vec.RawFirst();
    value = val;
    unsigned int sz = first == 0 ? 0 : static_cast<unsigned int>(vec.RawLast() - first);
    _WriteBarrier();
    unsigned int cap = first == 0 ? 0 : static_cast<unsigned int>(vec.capacity());
    if (sz < cap) {
        unsigned int* q = vec.RawLast();
        *q = static_cast<volatile unsigned int&>(value);
        vec.RawLastRef() = q + 1;
    } else {
        unsigned int* last = vec.RawLast();
        static_cast<unsigned int* volatile&>(where) = last;
        if (first > last) {
            _invalid_parameter_noinfo();
            last = static_cast<unsigned int* volatile&>(where);
        }
        std::vector<unsigned int>::iterator it;
        it._Mycont = &vec;
        it._Myptr = last;
        vec.insert(it, value);
    }
}

// FUNCTION: 0x007EBDD0
int Store::ReadFields(CResGFF* gff, unsigned int* structRef, unsigned int flags)
{
    struct {
        unsigned char willNotBuy[0x14];
        unsigned char willOnlyBuy[0x14];
        unsigned char storeList[0x14];
    } lists;
    struct {
        union { unsigned int rejectedType; unsigned int onlyBuyIndex; };
        int success;
        union { unsigned int rejectedStruct; unsigned int acceptedType; };
        union { unsigned int* insertPosition; unsigned int itemStruct; };
        unsigned int acceptedStruct;
    } locals;

    CCObject::ReadFields(gff, structRef, flags);
    locals.success = 0;
    int v = gff->ReadFieldINT(structRef, "MarkDown", &locals.success, markDown.Get());
    markDown.Set(v);
    v = gff->ReadFieldINT(structRef, "MarkUp", &locals.success, markUp.Get());
    markUp.Set(v);
    v = money;
    money = gff->ReadFieldINT(structRef, "StoreGold", &locals.success, v);
    v = maxBuyPrice;
    maxBuyPrice = gff->ReadFieldINT(structRef, "MaxBuyPrice", &locals.success, v);
    if (gff->GetList(lists.willNotBuy, structRef, "WillNotBuy") == 1) {
        unsigned int i = 0;
        if (gff->GetListCount(lists.willNotBuy) > i) {
            do {
                gff->GetListElement(&locals.rejectedStruct, lists.willNotBuy, i);
                locals.rejectedType = gff->ReadFieldINT(&locals.rejectedStruct, "BaseItem", &locals.success, 0);
                willNotBuy.push_back(locals.rejectedType);
                ++i;
            } while (i < gff->GetListCount(lists.willNotBuy));
        }
    }
    if (gff->GetList(lists.willOnlyBuy, structRef, "WillOnlyBuy") == 1) {
        locals.onlyBuyIndex = 0;
        if (gff->GetListCount(lists.willOnlyBuy) > 0) {
            do {
                gff->GetListElement(&locals.acceptedStruct, lists.willOnlyBuy, (volatile unsigned int&)locals.onlyBuyIndex);
                int result = gff->ReadFieldINT(&locals.acceptedStruct, "BaseItem", &locals.success, 0);
                AppendOnlyBuy(willOnlyBuy, result, locals.acceptedType, locals.insertPosition);
                ++locals.onlyBuyIndex;
            } while (locals.onlyBuyIndex < gff->GetListCount(lists.willOnlyBuy));
        }
    }
    if ((flags & 9) != 9) {
        if (gff->GetList(lists.storeList, structRef, "StoreList") == 1) {
            unsigned int i = 0;
            if (gff->GetListCount(lists.storeList) > i) {
                ItemRepository** repository = inventory.GetValueAddress();
                do {
                    gff->GetListElement(&locals.itemStruct, lists.storeList, i);
                    (*repository)->LoadItemsFromTemplate(gff, reinterpret_cast<int>(&locals.itemStruct));
                    ++i;
                } while (i < gff->GetListCount(lists.storeList));
            }
        }
        (*inventory.GetValueAddress())->SetMaxInventorySize(-1);
    }
    return 1;
}
