// Candidate for 0x00AD9060 FUN_00AD9060. Check: python tools/daocheck.py <this file>

class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface() {}
    };
};

extern GFxResourceData::DataInterface DAT_00C17D28;

// FUNCTION: 0x00AD9060
void FUN_00AD9060()
{
    DAT_00C17D28.GFxResourceData::DataInterface::~DataInterface();
}
