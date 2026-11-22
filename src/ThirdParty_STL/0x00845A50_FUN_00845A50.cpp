#include <stddef.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {  }
extern ECBase::ECString g_defaultMissingTextureName;
namespace Graphics { class Texture; }
namespace Multithreading { template<class T> struct SynchSafePointer { T* target; unsigned char weak; ~SynchSafePointer(){ Release(); } void Release(); bool operator==(const SynchSafePointer&) const; }; }
template<class T> __declspec(noinline) bool Multithreading::SynchSafePointer<T>::operator==(const SynchSafePointer& other) const { return target == other.target; }
struct Tree;
struct Node { Node* left; Node* parent; Node* right; ECBase::ECString key; Multithreading::SynchSafePointer<Graphics::Texture> value; unsigned char color, nil; };
namespace std { template<class T> struct _Tree_const_iterator { Tree* owner; Node* node; void _Inc(); _Tree_const_iterator() : owner(0),node(0) {} _Tree_const_iterator(Tree* t,Node* n):owner(t),node(n) {} }; }
template<class T> __declspec(noinline) void std::_Tree_const_iterator<T>::_Inc() { if(!owner) _invalid_parameter_noinfo(); if(node->nil) _invalid_parameter_noinfo(); else if(!node->right->nil) { node=node->right; while(!node->left->nil) node=node->left; } else { Node* parent; while(!(parent=node->parent)->nil && node==parent->right) node=parent; node=parent; } }
typedef std::_Tree_const_iterator<int> Iter;
struct Tree { int unk0; Node* head; int size; ECBase::ECString fallbackKey; Multithreading::SynchSafePointer<Graphics::Texture> fallbackValue; Iter FUN_0080EA00(Iter); __forceinline Iter begin() { Node* h=head; return Iter(this,h->left); } __forceinline Iter end() { return Iter(this,head); } };
struct CacheIterator { Iter iter; bool valid; CacheIterator() { iter.owner=0; iter.node=0; } CacheIterator(const CacheIterator& x) { iter.owner=x.iter.owner; iter.node=x.iter.node; valid=x.valid; } };
namespace TexManager { class TextureManager { public: int unk0; Tree tree; Multithreading::SynchSafePointer<Graphics::Texture> FindCachedTexture(ECBase::ECString&); void FUN_00845A50(); }; }
// Removes empty cached textures and entries sharing the missing texture, preserving its default name.
// FUNCTION: 0x00845A50
void TexManager::TextureManager::FUN_00845A50() {
 Multithreading::SynchSafePointer<Graphics::Texture> missing = FindCachedTexture(g_defaultMissingTextureName);
 Tree* p = &tree;
 CacheIterator it;
 if (p->size != 0) {
  Iter first = p->begin();
  it.iter = first; it.valid = true; bool valid = true;
  do {
   Multithreading::SynchSafePointer<Graphics::Texture>* value;
   if (valid) { if (!it.iter.owner) _invalid_parameter_noinfo(); if (it.iter.node == it.iter.owner->head) _invalid_parameter_noinfo(); value = &it.iter.node->value; }
   else value = &tree.fallbackValue;
   CacheIterator old; old.iter.owner=it.iter.owner; old.iter.node=it.iter.node; old.valid=valid;
   if (valid) { it.iter._Inc(); Iter end = tree.end(); if (it.iter.owner == 0 || it.iter.owner != end.owner) _invalid_parameter_noinfo(); if (it.iter.node == end.node) { valid = false; it.valid = valid; } else valid = it.valid; }
   if (!value->target) { if (old.valid) tree.FUN_0080EA00(old.iter); }
   else if (*value == missing) {
    ECBase::ECString* key;
    if (old.valid) { if (!old.iter.owner) _invalid_parameter_noinfo(); if (old.iter.node == old.iter.owner->head) _invalid_parameter_noinfo(); key = &old.iter.node->key; } else key = &tree.fallbackKey;
    if (!key->EqualsNoCase(&g_defaultMissingTextureName) && old.valid) tree.FUN_0080EA00(old.iter);
   }
  } while (valid);
 }
}





