#pragma once
// CGameObjectArray: the client's object table front (CClientExoApp +0xCC). An
// empty class: new 1 at 0x005DB858 with constructor 0x0079AF30 (the shared
// return-this stub); its methods go through WorldDatabase::Get() and never read
// this.
class CGameObject;
class CGameObject;

class CGameObjectArray
{
  public:
    CGameObjectArray();                                       // 0x0079AF30 (the shared return-this stub)
    ~CGameObjectArray();                                      // 0x005BDCF0 (folded destructor)
    unsigned int AddObject(unsigned int id, CGameObject *obj); // 0x00A580E0
    bool RemoveObject(unsigned int id, unsigned int *out);    // 0x00A58120
    bool GetGameObject(unsigned int id, CGameObject **out);          // 0x00A58190
    bool RemoveObject(unsigned int id);                       // 0x00A58210
};
typedef char CGameObjectArray_size[sizeof(CGameObjectArray) == 0x1 ? 1 : -1];
