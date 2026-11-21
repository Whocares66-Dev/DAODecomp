extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 T* first; T* last; static T s_default;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 T& element(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 T& operator[](unsigned i) { if (i < size()) return element(i); return s_default; }
};
}
struct EventListenerEntry { int eventType; };
class CCObject { public: int pad0[0xA7]; std::vector<EventListenerEntry*> eventListeners; EventListenerEntry* FindEventEntry(int eventType); };
// FUNCTION: 0x00697350
EventListenerEntry* CCObject::FindEventEntry(int eventType) {
 for(unsigned i=0; i<eventListeners.size(); ++i) {
  EventListenerEntry* e = eventListeners[i];
  if(e && e->eventType == eventType) return e;
 }
 return 0;
}
