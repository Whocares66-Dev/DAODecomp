#include <map>
#include "Gff4/Template.h"

template<class K,class V> class Map {
public:
 typedef std::map<K,V> Tree;
 Tree tree;
 struct Iterator {
  typename Tree::iterator it;
  bool valid;
  Iterator() {}
 };
 __forceinline Iterator Begin() {
  bool nonempty = tree.size()!=0;
  Iterator r;
  
  if(nonempty) { r.it=tree.begin(); r.valid=true; } else r.valid=false;
  return r;
 }
};
namespace Gff4 { class File; class Block {
public:
 File* file; unsigned typeWord; void* data; unsigned size; void* buffer;
 Map<unsigned,Block*>* children;
 void Clear();
}; }
typedef std::map<unsigned,Gff4::Block*>::const_iterator BlockConstIterator;

namespace std {
// The vector destructor is compiled separately at 0x004DDC20.
template<> vector<Gff4::Template>::~vector();
}

namespace Gff4 {
class File {
public:
    int pad0[7];                          // 0x00..0x1B
    std::vector<Template> templates;      // +0x1C, 0x10 bytes
    ~File();
};
}

// Stand-in for the object held at GdaStore+0x30 (its class name is not known).
class GdaStoreBackend {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned int vf6(unsigned int key);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual bool vf14(int row, unsigned int id, int* value);
};

class C2DASource;

class GdaStore {
public:
    int pad0[12];
    GdaStoreBackend* unk30;
    C2DASource* FindTable(unsigned int tableId);
    ~GdaStore();
    bool GetRowId(int row, int* value);
};

// From src/Resources/0x004DC430_Gff4_Block_Clear.cpp
// FUNCTION: 0x004DC430
void Gff4::Block::Clear() {
 if(children) {
  Map<unsigned,Block*>::Iterator i = children->Begin();
  if(i.valid) {
   for(;;) {
    bool cur=i.valid;
    Block** base=(Block**)children;
    if(cur) base=&i.it->second; else base+=4;
    Block* child=*base;
    if(child) { child->Clear(); ::operator delete(child); }
    std::map<unsigned,Block*>* t=&children->tree;
    if(!cur) break;
    i.it._Inc();
    if(i.it==t->end() || !i.valid) break;
   }
  }
  delete children;
  children=0;
 }
 ::operator delete(buffer); buffer=0; data=0;
}

// From src/Resources/0x004DDC70_Gff4_File_File.cpp
// FUNCTION: 0x004DDC70
Gff4::File::~File() {}

// From src/Resources/0x004DF4F0_GdaStore_GetRowId.cpp
// FUNCTION: 0x004DF4F0
bool GdaStore::GetRowId(int row, int* value)
{
    if (unk30 == 0)
        return false;
    unsigned int id = unk30->vf6(0x66fbc936);
    return unk30->vf14(row, id, value);
}
