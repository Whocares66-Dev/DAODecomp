// Unlock an ERF using its built-in obfuscated password or decoded offer text.
namespace std {
class wstring {
public:
    wstring(); wstring(const char*); ~wstring();
    wstring& operator=(const wstring&);
    int allocator; union { wchar_t buf[8]; wchar_t* ptr; } storage;
    unsigned int size, capacity;
    wchar_t& operator[](unsigned int i) { if (i <= size) { return (capacity >= 8 ? storage.ptr : storage.buf)[i]; } return (capacity >= 8 ? storage.ptr : storage.buf)[size]; }
};
}
namespace ECResMan { class ErfSource { public: char pad[0x94]; int id; bool SetKeyFromPassword(void*); }; }
class OfferManager { public: bool GetDecodedOfferTextById(int, void*); void SetOfferSeen(int, bool); };
class Core { public: template<class T> int VectorIndexOf(T*); };
namespace std { template<class T> class vector : public Core { public: void push_back(const T&); char data[16]; }; }
class OnlineFeatures { public: bool UnlockErfSource(ECResMan::ErfSource*); char pad[0x6c90]; std::vector<unsigned int> list; char pad2[0x6d1c-0x6ca0]; OfferManager* offerMgr; };
// FUNCTION: 0x00487840
bool OnlineFeatures::UnlockErfSource(ECResMan::ErfSource* source) {
 ECResMan::ErfSource* erfSource = source;
 bool result = false; std::wstring password; int id = source->id;
 switch(id) {
 case 100: password = "<REDACTED_DLC_KEY>"; break;
 case 0x65: password = "<REDACTED_DLC_KEY>"; break;
 case 0x66: password = "<REDACTED_DLC_KEY>"; break;
 case 0x67: password = "<REDACTED_DLC_KEY>"; break;
 case 0x68: password = "<REDACTED_DLC_KEY>"; break;
 case 0x69: password = "<REDACTED_DLC_KEY>"; break;
 case 0x6a: password = "<REDACTED_DLC_KEY>"; break;
 case 0x6b: password = "<REDACTED_DLC_KEY>"; break;
 case 0x6c: password = "<REDACTED_DLC_KEY>"; break;
 case 0x6d: password = "<REDACTED_DLC_KEY>"; break;
 case 0x6e: password = "<REDACTED_DLC_KEY>"; break;
 case 0x6f: password = "<REDACTED_DLC_KEY>"; break;
 case 0x70: password = "<REDACTED_DLC_KEY>"; break;
 case 0x71: password = "<REDACTED_DLC_KEY>"; break;
 case 0x72: password = "<REDACTED_DLC_KEY>"; break;
 case 0x73: password = "<REDACTED_DLC_KEY>"; break;
 case 0x74: password = "<REDACTED_DLC_KEY>"; break;
 case 0x75: password = "<REDACTED_DLC_KEY>"; break;
 case 0x76: password = "<REDACTED_DLC_KEY>"; break;
 case 0x77: password = "<REDACTED_DLC_KEY>"; break;
 case 0x78: password = "<REDACTED_DLC_KEY>"; break;
 case 0x79: password = "<REDACTED_DLC_KEY>"; break;
 case 0x7a: password = "<REDACTED_DLC_KEY>"; break;
 case 0x7b: password = "<REDACTED_DLC_KEY>"; break;
 case 0x7c: password = "<REDACTED_DLC_KEY>"; break;
 case 0x7d: password = "<REDACTED_DLC_KEY>"; break;
 case 0x7e: password = "<REDACTED_DLC_KEY>"; break;
 case 0x7f: password = "<REDACTED_DLC_KEY>"; break;
 case 0x80: password = "<REDACTED_DLC_KEY>"; break;
 case 0x81: password = "<REDACTED_DLC_KEY>"; break;
 case 0x82: password = "<REDACTED_DLC_KEY>"; break;
 case 0x83: password = "<REDACTED_DLC_KEY>"; break;
 case 0x84: password = "<REDACTED_DLC_KEY>"; break;
 case 0x85: password = "<REDACTED_DLC_KEY>"; break;
 case 0x86: password = "<REDACTED_DLC_KEY>"; break;
 case 0x87: password = "<REDACTED_DLC_KEY>"; break;
 case 0x88: password = "<REDACTED_DLC_KEY>"; break;
 case 0x8a: password = "<REDACTED_DLC_KEY>"; break;
 case 0x8b: password = "<REDACTED_DLC_KEY>"; break;
 case 0x8c: password = "<REDACTED_DLC_KEY>"; break;
 case 0x8e: password = "<REDACTED_DLC_KEY>"; break;
 case 0x8f: password = "<REDACTED_DLC_KEY>"; break;
 case 0x90: password = "<REDACTED_DLC_KEY>"; break;
 case 0x91: password = "<REDACTED_DLC_KEY>"; break;
 case 0x92: password = "<REDACTED_DLC_KEY>"; break;
 case 0x93: password = "<REDACTED_DLC_KEY>"; break;
 case 0x94: password = "<REDACTED_DLC_KEY>"; break;
 case 0x95: password = "<REDACTED_DLC_KEY>"; break;
 case 0x96: password = "<REDACTED_DLC_KEY>"; break;
 }
 if (password.size == 0) {
   if (offerMgr && offerMgr->GetDecodedOfferTextById(id, &password)) {
     result = source->SetKeyFromPassword(&password);
     offerMgr->SetOfferSeen(id, result);
   }
 } else {
   for (unsigned int i = 0; i < password.size; ++i) password[i] = (password[i] - 'A') / 2 + '0';
   result = source->SetKeyFromPassword(&password);
   OfferManager* mgr = offerMgr; if (mgr != 0) mgr->SetOfferSeen(id, result);
 }
 if (!result && list.VectorIndexOf((unsigned int*)&erfSource) == -1) list.push_back((unsigned int&)erfSource);
 return result;
}


