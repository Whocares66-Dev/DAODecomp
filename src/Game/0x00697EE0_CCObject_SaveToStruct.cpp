extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();
#include "CCObject.h"
#include "Gff4/BlockRef.h"
#include "CClientExoApp.h"
#include "AnimBase.h"
#include "Command.h"
#include "CurrentActionQueue.h"
#include "LocString.h"
#include "Quaternion.h"
#include "Math/Vector3.h"

extern ECBase::ECString g_emptyString;

template<> __declspec(noalias) std::pair<std::list<Command*>::iterator, bool>::pair();
template<> __declspec(noalias) Command** ECBase::ECList<Command*>::GetFirst(Cursor* cursor);
template<> __declspec(noalias) Command** ECBase::ECList<Command*>::GetNext_0xC(Cursor* cursor);
template<> std::list<Command*>::size_type std::list<Command*>::size() const;

static __forceinline Command*& ReadCurrentCommand(Core::ListQueue<Command*>& queue, const ECBase::ECList<Command*>::Cursor* __restrict position)
{
    if (position->second) {
        return *position->first;
    }
    return queue.unkC;
}

// FUNCTION: 0x00697EE0
void CCObject::SaveToStruct(void* p)
{
    Gff4::BlockRef* out = static_cast<Gff4::BlockRef*>(p);
    // Optional fields share scratch storage once their previous values are saved.
    struct Scratch16 { int a, b, c, d; } orientationScratch, valueScratch;
    CGameObject::SaveToStruct(p);
    out->SetVector3(4, &position);
    if (out->HasField(5)) {
        Quaternion& temp = *reinterpret_cast<Quaternion*>(&orientationScratch);
        Quaternion* q;
        AnimBase* anim = GetAnimation();
        if (anim) {
            q = static_cast<Quaternion*>(anim->GetOrientation(&temp));
        } else {
            const Vector3* orient = reinterpret_cast<const Vector3*>(&orientation);
            q = Quaternion::FromYawPitchRoll(&temp, Vector3::ToAngle(*orient), Vector3::Elevation(orient), 0.0f);
        }
        Quaternion& value = *reinterpret_cast<Quaternion*>(&valueScratch);
        value.x = q->x;
        value.y = q->y;
        value.z = q->z;
        value.w = q->w;
        out->SetQuaternion(5, &value);
    }
    if (out->HasField(0x3f80) && GetAnimation()) {
        unsigned n = GetAnimation()->nextAnimId;
        out->SetUInt32(0x3f80, &n);
    }
    if (EffectsHolder::HasEffectListField(p)) {
        SEffectsHolder::WriteToSave(p);
    }
    if (out->HasField(0x3f49)) {
        unsigned char b = active && !deactivationPending;
        out->SetUInt8(0x3f49, &b);
    }
    if (out->HasField(0x3f5c)) {
        unsigned char b = static_cast<unsigned char>(immortal);
        out->SetUInt8(0x3f5c, &b);
    }
    if (out->HasField(0x3f7a)) {
        unsigned char b = plot;
        out->SetUInt8(0x3f7a, &b);
    }
    ECBase::ECString name(wsA);
    if (out->HasField(3)) {
        out->SetStringById(3, &name);
    }
    if (ScriptVariableTable::SaveStructHasList(p)) {
        scriptVariables.WriteToSave(out);
    }
    if (eventScriptSet && out->HasField(0x3f5d)) {
        out->SetStringById(0x3f5d, &eventScriptName);
    }
    if (out->HasField(0x3f7f)) {
        int* field = static_cast<int*>(out->GetField(0x3f7f));
        if (field) {
            if (field[1] == 14) {
                LocString* s = nameAttribute.GetValueAddress();
                if (s->isLiteral) {
                    out->SetStringById(0x3f7f, s->GetText());
                }
            } else {
                out->SetTlkString(0x3f7f, nameAttribute.GetValueAddress());
            }
        }
    }
    ECBase::ECString tag(tagText);
    if (name == tag) {
        tag = g_emptyString;
    }
    out->SetStringById(0x3f5e, &tag);
    if (*reinterpret_cast<int*>(static_cast<char*>(g_clientExoApp->GetLoadingData()) + 0x70)) {
        {
            Gff4::BlockRef& list = *reinterpret_cast<Gff4::BlockRef*>(&orientationScratch);
            if (out->HasField(0x4151) && (out->GetStructListField(&list, 0x4151), list.block)) {
                list.ResizeList(commandQueue.size());
                if (commandQueue.size() > 0) {
                    ECBase::ECList<Command*>::Cursor it;
                    commandQueue.GetFirst(&it);
                    unsigned index = 0;
                    while (it.second) {
                        Command* cmd = ReadCurrentCommand(commandQueue, &it);
                        Gff4::BlockRef& element = *reinterpret_cast<Gff4::BlockRef*>(&valueScratch);
                        list.GetStructListElement(&element, index);
                        if (cmd && element.block) {
                            cmd->Write(0, 0, element);
                        }
                        commandQueue.GetNext_0xC(&it);
                        ++index;
                    }
                }
            }
        }
        if (out->HasField(0x4164)) {
            Gff4::BlockRef& list = *reinterpret_cast<Gff4::BlockRef*>(&orientationScratch);
            out->GetStructField(&list, 0x4164);
            if (list.block) {
                CurrentActionQueue* queue = currentActionQueue;
                if (queue) {
                    queue->Write(&list);
                } else {
                    CurrentActionQueue::WriteBlank(&list);
                }
            }
        }
    } else {
        {
            Gff4::BlockRef& block = *reinterpret_cast<Gff4::BlockRef*>(&valueScratch);
            if (out->HasField(0x4151) && (out->GetStructListField(&block, 0x4151), block.block)) {
                block.ResizeList(0);
            }
        }
        if (out->HasField(0x4164)) {
            Gff4::BlockRef& block = *reinterpret_cast<Gff4::BlockRef*>(&valueScratch);
            out->GetStructField(&block, 0x4164);
            if (block.block) {
                CurrentActionQueue::WriteBlank(&block);
            }
        }
    }
}
