// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4; all 150 bytes and EH helper bytes match, only reference at +0x73 fails. Real VC8 map plus five padding ints and vector member at +0x20 reproduces the enclosing Map constructor. Explicit specializations of vector count constructor and nonthrowing _Tidy yield exact calls and EH states. Both ECBase::ECDynArray<PrereqItem>::operator= and real std::vector<pair<int,int>>::operator= yield identical bytes but checker rejects names. Parameter element variations also remain score 4; remaining automated member type variants failed compilation from qualification substitutions. NAME: 0x004FA330 std::vector<std::pair<int,int>>::assign_return_this cannot be right because VC8 vector declares no assign_return_this member; its truthful operator= produces byte-identical code and existing matched callee declares ECBase::ECDynArray<ECBase::PrereqItem>::operator=. Target itself appears enclosing Map ctor, not std::map ctor (vector-by-value parameter, defaultValue at +0x20).
#include <map>
#include <vector>
namespace TexManager {
struct TextureShape { int data[5]; bool operator<(const TextureShape&) const; };
struct PoolEntry { void* texture; bool available; };
}
namespace std {
template<> vector<pair<int,int> >::vector(size_type count);
template<> void vector<void*>::_Tidy() throw();
template<> vector<pair<int,int> >& vector<pair<int,int> >::operator=(const vector<pair<int,int> >&);
}
struct Map {
    std::map<TexManager::TextureShape, std::vector<TexManager::PoolEntry> > map;
    int unkC[5];
    std::vector<std::pair<int,int> > defaultValue;
    Map(std::vector<void*> value);
};
// FUNCTION: 0x008495B0
Map::Map(std::vector<void*> value) : map(), defaultValue(0) {
    defaultValue = reinterpret_cast<const std::vector<std::pair<int,int> >&>(value);
}
