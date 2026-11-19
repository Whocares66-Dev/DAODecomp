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
    virtual int Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    CDataArraysData CDataArrays_data;
};

// FUNCTION: 0x00A59E30
bool CDataArrays::NotEquals(unsigned int arg)
{
    int r = Equals((const void*)arg);
    return !r;
}
