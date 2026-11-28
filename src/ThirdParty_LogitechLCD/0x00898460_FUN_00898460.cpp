#include "GraphicsStructures/StreamDataXMLBuilder.h" // verified class header (tools/adopt.py)

struct CEzLcdPage
{
    GraphicsStructures::StreamDataXMLBuilder *GetObjectW(int objectId);
    int FUN_00898460(int objectId, int indexType);
};

// FUNCTION: 0x00898460
int CEzLcdPage::FUN_00898460(int objectId, int indexType)
{
    if (indexType != 0)
    {
        GraphicsStructures::StreamDataXMLBuilder *object = GetObjectW(objectId);
        if (object != 0)
        {
            object->GraphicsStructures::StreamDataXMLBuilder::SetIndexType(indexType);
            return 0;
        }
    }
    return 0x80004005;
}
