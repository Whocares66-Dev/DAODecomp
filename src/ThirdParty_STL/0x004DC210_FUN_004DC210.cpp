#include <stddef.h>
void __cdecl _invalid_parameter_noinfo();
extern unsigned int DAT_00AF0F9C;
namespace std {
template<class K, class V> struct map {
 struct Node { Node* left; Node* parent; Node* right; int unkC; V value; };
 struct iterator { map* owner; Node* node; };
 void* unk0; Node* head; unsigned int size;
 void erase(iterator*, map*, Node*); iterator erase(iterator, iterator);

};
}
template<class K, class V> struct Map : std::map<K,V> {
 struct Result { typename std::map<K,V>::iterator it; bool found; };
 Result TryFind(const K&);
};
namespace Gff4 { class Block { public:
 char pad0[0x14]; Map<unsigned int, unsigned int>* unk14;
 void WriteUint32(unsigned int, unsigned int*);
 bool FUN_004DC210(unsigned int, unsigned int*);
}; }
// Removes a mapped value and writes the supplied field.
// FUNCTION: 0x004DC210
bool Gff4::Block::FUN_004DC210(unsigned int key, unsigned int* out) {
 *out = 0;
 if (unk14) {
 { Map<unsigned int, unsigned int>::Result result = unk14->TryFind(key);
  if (result.found) {
   std::map<unsigned int, unsigned int>* owner = result.it.owner;
   if (!owner) _invalid_parameter_noinfo();
   std::map<unsigned int, unsigned int>::Node* node = result.it.node;
   if (node == owner->head) _invalid_parameter_noinfo();
   *out = node->value;
   unk14->erase(&result.it, owner, node);
  }
  }
  if (unk14->size == 0) {
   Map<unsigned int, unsigned int>* m = unk14;
   if (m) { std::map<unsigned int, unsigned int>::iterator first = {m, m->head->left}; std::map<unsigned int, unsigned int>::iterator last = {m, m->head}; m->erase(first, last); operator delete(m->head); m->head = 0; m->size = 0; operator delete(m); }
   unk14 = 0;
  }
 }
 WriteUint32(key, &DAT_00AF0F9C);
 return true;
}






