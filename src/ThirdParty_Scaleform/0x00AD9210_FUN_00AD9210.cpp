// Candidate for 0x00AD9210 FUN_00AD9210. Check: python tools/daocheck.py <this file>

namespace GFxResourceData {
class DataInterface {
public:
    virtual ~DataInterface() {}
};
}

// the global at 0x00C1B7AC: an object of the class, constructed in place
extern GFxResourceData::DataInterface DAT_00C1B7AC;

// FUNCTION: 0x00AD9210
void FUN_00AD9210()
{
    DAT_00C1B7AC.GFxResourceData::DataInterface::DataInterface();
}
