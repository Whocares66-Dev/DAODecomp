namespace GUI { class ChampionshipScoreboardEntry; }
namespace ECBase { template<class T> class ECDynArray {}; }
namespace std { template<class T> class vector { public: vector(const vector&); ~vector(); int pad[3]; }; }
namespace SmartData {
class InternalStorage {};
class IAttribute { public: IAttribute() {} virtual void FindMember(); virtual ~IAttribute(); };
template<class T> class __declspec(novtable) IndexedPointerMemberLookup : public IAttribute {
public:
 __forceinline IndexedPointerMemberLookup(const IndexedPointerMemberLookup& other) { ((std::vector<unsigned int>*)((char*)this+12))->std::vector<unsigned int>::vector(*(const std::vector<unsigned int>*)( (const char*)&other+12)); *(int*)((char*)this+8) = 0; }
 ~IndexedPointerMemberLookup() {}
};
class ObserverNotification { public: ObserverNotification() {} virtual ~ObserverNotification(); int unk04; };
template<class T, template<class> class L, class S, class N> class Attribute : public L<T>, public N {
public:
 Attribute(const Attribute& other);
 virtual void FindMember();
 virtual ~Attribute();
 int pad0C[3];
};
}
// FUNCTION: 0x0072CBB0
template<> SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> >(other) {}


