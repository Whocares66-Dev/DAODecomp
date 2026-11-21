void _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline T& vec_at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned int i) {
        if (i < size()) return vec_at(i);
        return s_default;
    }
};
}
struct EventListenerEntry { unsigned int eventId; };
class CCModule {
public:
    int pad0[0x184 / 4];
    std::vector<EventListenerEntry*> eventListeners;
    EventListenerEntry* FindEventListener(unsigned int eventId);
};
// FUNCTION: 0x005FE8A0
EventListenerEntry* CCModule::FindEventListener(unsigned int eventId) {
    for (unsigned int i=0; ; ++i) {
        if (!(i < eventListeners.size())) return 0;
        EventListenerEntry* e=eventListeners[i];
        if (e && e->eventId == eventId) return e;
    }
}
