#include "Physics/UserDataEncoder.h"
#include "ECBase/ECString.h"
#include <string.h>

namespace std {
template<> void vector<Physics::ActorUserRecord>::resize(size_type);
template<> void vector<Physics::ShapeUserRecord>::resize(size_type);
template<> vector<unsigned int>::iterator vector<unsigned int>::insert(iterator, const unsigned int&);
}

__forceinline Physics::ActorUserRecord& AtActor(ECBase::ECDynArray<Physics::ActorUserRecord>& arr, unsigned int index)
{
    return index < arr.size() ? arr.ElementAt(index) : ECBase::ECDynArray<Physics::ActorUserRecord>::s_default;
}

__forceinline Physics::ShapeUserRecord& AtShape(ECBase::ECDynArray<Physics::ShapeUserRecord>& arr, unsigned int index)
{
    return index < arr.size() ? arr.ElementAt(index) : ECBase::ECDynArray<Physics::ShapeUserRecord>::s_default;
}

__forceinline void AppendValue(ECBase::ECDynArray<unsigned int>& arr, unsigned int value, const unsigned int& entry)
{
    if (arr.size() < arr.capacity()) {
        unsigned int* last = arr.RawLast();
        *last = value;
        arr.RawLastRef() = last + 1;
    } else {
        arr.insert(arr.end(), entry);
    }
}

__forceinline void AppendEncoded(Physics::UserDataEncoder* self, const unsigned int& entry, const ECBase::ECString& text)
{
    char* buffer = reinterpret_cast<char*>(entry);
    strcpy(buffer, text.ToNarrow().c_str());
    AppendValue(self->unk2C, reinterpret_cast<unsigned int>(buffer), entry);
}

#pragma strict_gs_check(on)
// FUNCTION: 0x0082A370
const char* Physics::UserDataEncoder::EncodeUserProperties(NxActor* actor)
{
    ECBase::ECString text;
    ECBase::ECString part;
    if (!actor->userData) {
        text.append(L"-1");
    } else {
        if (actorRecords.size() <= actorRecordCount)
            actorRecords.resize(actorRecords.size() + 32);
        AtActor(actorRecords, actorRecordCount) = *static_cast<ActorUserRecord*>(actor->userData);
        AtActor(actorRecords, actorRecordCount).ResetObjectAndOwner();
        ECBase::ECString::Format(&part, L"%d", actorRecordCount);
        text.append(part);
        ++actorRecordCount;
    }

    unsigned int count = actor->getNbShapes();
    NxShape* const* shapeList = actor->getShapes();
    for (unsigned int i = 0; i < count; ++i) {
        if (!shapeList[i]->userData) {
            text.append(L",-1");
        } else {
            if (shapeRecords.size() <= shapeRecordCount)
                shapeRecords.resize(shapeRecords.size() + 32);
            AtShape(shapeRecords, shapeRecordCount) = *static_cast<ShapeUserRecord*>(shapeList[i]->userData);
            AtShape(shapeRecords, shapeRecordCount).ResetOwner();
            ECBase::ECString::Format(&part, L",%d", shapeRecordCount);
            text.append(part);
            ++shapeRecordCount;
        }
    }
    char* result = new char[text.size() + 1];
    AppendEncoded(this, reinterpret_cast<unsigned int>(result), text);
    return result;
}
