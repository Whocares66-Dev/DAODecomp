#include "PCH/ScriptingPCH.h"
#include "EventListener.h"
#include "CExoGFF.h"

// FUNCTION: 0x00706270
EventListener::EventListener() : objects(0)
{
    eventType = 0;
}

// FUNCTION: 0x00706290
int EventListener::ReadFromGff3(CResGFF *gff, unsigned int *structRef)
{
    unsigned int structHandle;
    int success;
    CResGFF::ListRef list;

    eventType = gff->ReadFieldINT(structRef, "EventType", &success, 0);
    if (gff->GetList(&list, structRef, "OjbectList") == 1)
    {
        for (int index = 0; index < static_cast<int>(gff->GetListCount(&list)); ++index)
        {
            gff->GetListElement(&structHandle, &list, index);
            objects.push_back(gff->ReadFieldINT(&structHandle, "ObjectId", &success, 0));
        }
    }
    return 1;
}
