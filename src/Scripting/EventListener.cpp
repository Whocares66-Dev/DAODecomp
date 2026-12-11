#include "PCH/ScriptingPCH.h"
#include "EventListener.h"
#include "CExoGFF.h"

// The game calls these VC8 vector members out of line.
#pragma inline_depth(0)

// FUNCTION: 0x00706270
EventListener::EventListener() : objects(0)
{
    eventType = 0;
}

// FUNCTION: 0x00706290
int EventListener::ReadFromGff3(CResGFF *resGff, unsigned int *structRef)
{
    unsigned int structHandle;
    unsigned int objectId;
    int success;
    CResGFF::ListRef list;
    CResGFF *gff = resGff;

    eventType = gff->ReadFieldINT(structRef, "EventType", &success, 0);
    if (gff->GetList(&list, structRef, "OjbectList") == 1)
    {
        unsigned int index = 0;
        unsigned int count = gff->GetListCount(&list);
        while ((int)index < (int)count)
        {
            gff->GetListElement(&structHandle, &list, index);
            objectId = gff->ReadFieldINT(&structHandle, "ObjectId", &success, 0);
            objects.push_back(objectId);
            index = index + 1;
            count = gff->GetListCount(&list);
        }
    }
    return 1;
}

#pragma inline_depth()
