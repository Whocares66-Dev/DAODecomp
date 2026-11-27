#include "GUI/GUIScreenshots.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/PNGFileAccess.h"

extern unsigned int DAT_00AF0448;
extern unsigned int DAT_00AF0458;

inline ECFileAccess::PNGFileAccess::~PNGFileAccess() {}

static __forceinline const ECBase::ECString& FindAlias(const ECBase::ECString& name) {
    return *static_cast<const ECBase::ECString*>(ECFileAccess::Aliases::Get()->Find(&name));
}

// FUNCTION: 0x00720CD0
void GUI::GUIScreenshots::SaveChangedDescriptions() {
    ECBase::ECString basePath(FindAlias(L"SCREENSHOTS"));
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> StringAttr;
    ECBase::ECDynArray<StringAttr>* fileList = listA.GetValueAddress();
    for (unsigned int i = 0; i < fileList->InlineSize(); ++i) {
        if (listE.GetValueAddress()->operator[](i).Get() == true) {
            ECFileAccess::PNGFileAccess png(
                &(basePath + *(*fileList)[i].GetValueAddress()),
                reinterpret_cast<void*>(DAT_00AF0448),
                reinterpret_cast<void*>(DAT_00AF0458),
                reinterpret_cast<void*>(2));
            if (png.handle != reinterpret_cast<void*>(-1) && png.descriptionWritten == 1) {
                png.WriteTextChunk(L"Description", *(*listB.GetValueAddress())[i].GetValueAddress());
            }
        }
    }
}
