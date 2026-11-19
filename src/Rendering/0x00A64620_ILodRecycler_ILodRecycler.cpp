// Candidate for 0x00A64620 ILodRecycler::ILodRecycler. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ILodRecycler {
public:
    ILodRecycler();
    virtual ~ILodRecycler();
    virtual bool AcquireObject(unsigned int level, unsigned int id) = 0;
    virtual void ReleaseObject(unsigned int level, unsigned int id) = 0;
    static ILodRecycler* s_instance;
};

ILodRecycler* ILodRecycler::s_instance;

// FUNCTION: 0x00A64620
ILodRecycler::ILodRecycler()
{
    s_instance = this;
}
