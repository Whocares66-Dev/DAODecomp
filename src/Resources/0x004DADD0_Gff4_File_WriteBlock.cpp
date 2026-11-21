#include <map>
#include <string.h>
#include "Gff4/TypeWord.h"

template<class K, class V>
class Map {
public:
 typedef std::map<K,V> Tree;
 Tree tree;
 K fallbackKey;
 V fallback;
 struct Iterator {
  typename Tree::const_iterator it;
  bool valid;
  Iterator() {}
 };
 __forceinline Iterator Begin() {
  bool nonempty = tree.size() != 0;
  Iterator first;
  if (nonempty) { first.it = tree.begin(); first.valid = true; }
  else first.valid = false;
  return first;
 }
};
namespace Gff4 {
class File;
class Block {
public:
 File* file;
 unsigned typeWord;
 unsigned char* data;
 unsigned size;
 void* buffer;
 Map<unsigned,Block*>* children;
 unsigned ReadUint32Checked(unsigned offset, TypeWord type);
 __forceinline unsigned ReadAt(unsigned key) { return ReadUint32Checked(key, TypeWord(4)); }
};
class File { public: bool WriteBlock(Block*, unsigned, unsigned char*, unsigned); };
}
// FUNCTION: 0x004DADD0
bool Gff4::File::WriteBlock(Block* block, unsigned offset, unsigned char* dest, unsigned capacity)
{
 unsigned size = block->size;
 if (offset > capacity) return false;
 if (size + offset > capacity) return false;
 memmove(dest + offset, block->data, size);
 Map<unsigned,Block*>* children = block->children;
 if (children) {
  Map<unsigned,Block*>::Iterator cursor = children->Begin();
  if (cursor.valid) {
   for (;;) {
    Block* const* value;
    if (cursor.valid) value = &cursor.it->second;
    else value = &children->fallback;
    Block* child = *value;
    if (child) {
     const unsigned* key;
     if (cursor.valid) key = &cursor.it->first;
     else key = &children->fallbackKey;
     unsigned off = block->ReadAt(*key);
     if (!WriteBlock(child, off, dest, capacity)) return false;
    }
    Map<unsigned,Block*>::Tree* tree = &children->tree;
    if (!cursor.valid) break;
    ++cursor.it;
    if (cursor.it == tree->end() || !cursor.valid) break;
   }
  }
 }
 return true;
}
