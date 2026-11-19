// Candidate for 0x00A58210 CGameObjectArray::RemoveObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CGameObjectArray {
public:
    bool RemoveObject(unsigned int id, unsigned int *out);
    bool RemoveObject(unsigned int id);
};

// FUNCTION: 0x00A58210
bool CGameObjectArray::RemoveObject(unsigned int id)
{
    return RemoveObject(id, &id);
}
