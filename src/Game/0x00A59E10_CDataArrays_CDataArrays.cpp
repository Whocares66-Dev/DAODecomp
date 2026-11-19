// Candidate for 0x00A59E10 CDataArrays::CDataArrays.

struct CDataArraysData {
    void* integers;
    void* floats;
    void* flags;
    void* objects;
    void* strings;
    void* vectors;
    void* quaternions;
};

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    CDataArraysData CDataArrays_data;
};

// FUNCTION: 0x00A59E10
CDataArrays::CDataArrays()
{
    CDataArrays_data.integers = 0;
    CDataArrays_data.floats = 0;
    CDataArrays_data.flags = 0;
    CDataArrays_data.objects = 0;
    CDataArrays_data.strings = 0;
    CDataArrays_data.vectors = 0;
    CDataArrays_data.quaternions = 0;
}
