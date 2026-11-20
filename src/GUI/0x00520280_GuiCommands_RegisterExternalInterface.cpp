unsigned int Crc32(const unsigned char*, unsigned int);
void __cdecl operator_delete(void*);
namespace std {
template<class K, class V> struct map { V& operator[](const K&); };
class string {
public:
 int hdr; char* buf; int pad0[3]; unsigned size, cap;
 ~string() { if (cap >= 16) operator_delete(buf); cap = 15; size = 0; *(char*)&buf = 0; }
 const unsigned char* Data() const { return cap >= 16 ? (const unsigned char*)buf : (const unsigned char*)&buf; }
};
class wstring {
public:
 int pad0[5]; unsigned len; int cap;
 string FUN_004C3AE0();
};
}
__forceinline unsigned Hash(const std::string& temp, std::wstring* name) { unsigned len = name->len; return Crc32(temp.Data(), len); }
typedef void (*FSCommandFn)();
class GuiCommands {
public:
 int pad0[5]; std::map<unsigned int, FSCommandFn> externalInterfaceCommands;
 void RegisterExternalInterface(std::wstring* name, FSCommandFn handler);
};
// FUNCTION: 0x00520280
void GuiCommands::RegisterExternalInterface(std::wstring* name, FSCommandFn handler) {
 unsigned int key = Hash(name->FUN_004C3AE0(), name);
 externalInterfaceCommands[key] = handler;
}

