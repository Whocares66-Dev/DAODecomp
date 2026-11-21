namespace std { class wstring { public: wstring(const wchar_t*); ~wstring(); int buf[7]; }; }
class LocString { public: void* GetText(); int pad[10]; };
class ItemMove { public: unsigned char success; char pad0[0x37]; LocString message; ~ItemMove(); };
class ItemPossessor { public: ItemMove MoveAllItemsIn(unsigned int); };
namespace GUI { class InvokeCallbackMessage { public: InvokeCallbackMessage(const std::wstring&, const std::wstring&, std::wstring*); ~InvokeCallbackMessage(); int pad[0x58/4]; }; }
namespace Messages { bool Send(const GUI::InvokeCallbackMessage&, void*); }
class CClientExoApp { public: char pad0[0x158]; void* guiSystem; };
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
class AcquireAllItemsMsg { public: int unk0; unsigned int sourceId; };
class CCCreature { public: char pad0[0x440]; ItemPossessor possessor; unsigned char HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMsg*); };
class InventoryFlagsGuard { public: unsigned int old; __forceinline InventoryFlagsGuard() : old(g_inventoryFlags) { g_inventoryFlags |= 0x424; } __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = old; } };
// FUNCTION: 0x006A1FD0
unsigned char CCCreature::HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMsg* msg) {
    InventoryFlagsGuard guard;
    ItemMove move = possessor.MoveAllItemsIn(msg->sourceId);
    if (!move.success) {
        std::wstring function(L"Inventory.FlashFullOverlay");
        std::wstring movie(L"inventory");
        Messages::Send(GUI::InvokeCallbackMessage(movie, function, (std::wstring*)move.message.GetText()), g_clientExoApp->guiSystem);
    }
    return move.success;
}
