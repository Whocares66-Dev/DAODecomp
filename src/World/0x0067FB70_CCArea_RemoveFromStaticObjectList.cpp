// Candidate for 0x0067FB70 CCArea::RemoveFromStaticObjectList.

class Core {
public:
    void VectorRemoveValue(void* value);
};

class CCArea {
public:
    int pad0[0x670 / 4];
    Core staticObjectIds;
    void RemoveFromStaticObjectList(unsigned int id);
};

// FUNCTION: 0x0067FB70
void CCArea::RemoveFromStaticObjectList(unsigned int id)
{
    staticObjectIds.VectorRemoveValue(&id);
}
