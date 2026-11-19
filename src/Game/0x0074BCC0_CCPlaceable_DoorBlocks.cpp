// Candidate for 0x0074BCC0 CCPlaceable::DoorBlocks.

class PlaceableStateTable {
public:
    unsigned int GetBlockVis(int state);
};

// keeps its own CCPlaceable: C2065 'field_0x2C5' : undeclared identifier
class CCPlaceable {
public:
    int pad0[0x2C0 / 4];
    unsigned char pad2[5];
    unsigned char field_0x2C5;
    unsigned char pad1[0x654 - 0x2C6];
    PlaceableStateTable* stateTable;
    unsigned short state;
    bool DoorBlocks();
};

// FUNCTION: 0x0074BCC0
bool CCPlaceable::DoorBlocks()
{
    if (field_0x2C5 == 1 && stateTable != 0)
        return stateTable->GetBlockVis(state) != 0;
    return false;
}
