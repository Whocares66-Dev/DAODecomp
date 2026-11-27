#include "CSCommandHandler.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CDataArrays.h"
#include "WideStringStream.h"
#include "Math/Vector3.h"
#undef GetObject

WideStringStream& __cdecl operator<<(WideStringStream& stream, const Vector3& position);

__forceinline CDataArrays* CommandData(Command* command)
{
    return command->data;
}

__forceinline Vector3 ToVector3(const Math::Vector4f& v)
{
    Vector3 r;
    r.x = v.x;
    r.y = v.y;
    r.z = v.z;
    return r;
}

// FUNCTION: 0x00746F00
int CSCommandHandler::MoveToObjectStart(Command* command, CCObject* object)
{
    CCCreature* self = object->GetCreature();
    if (self) {
        WideStringStream trace;
        {
            struct { float x, y, z, pad; } pos;
            pos.x = self->position.x;
            pos.y = self->position.y;
            pos.z = self->position.z;
            trace << "Position before command: ";
            trace.stream.clear();
            trace << *reinterpret_cast<const Vector3*>(&pos);
        }
        {
            self->DebugTraceByTag(0x20, self->tagText, trace.str());
        }

        CDataArrays* actionData = new CDataArrays(*CommandData(command));
        actionData->SetInteger(2, GetMovementMode(self, command->type));

        unsigned int targetId = actionData->GetObject(0);
        CCObject* target = g_clientExoApp->GetObjectById(targetId);
        if (target) {
            if (target->AsPlaceable())
                self->AddSubAction(4, (int)actionData, 0, 0, 0);
            else
                self->AddSubAction(15, (int)actionData, 0, 0, 0);
        } else {
            return 0;
        }
    }
    return 1;
}
