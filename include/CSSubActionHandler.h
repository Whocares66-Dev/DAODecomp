#pragma once
// CSSubActionHandler: the combat sub-action handler AIMaster creates (+0x70). 0xC8 bytes (AIMaster::AIMaster
// 0x0064B3B3 pushes 0xC8 before operator new, then CSSubActionHandler::CSSubActionHandler 0x007AB830); two virtual
// slots (destructor, Initialize, called through [vftable+4] at 0x0064B3E1). Members not read yet: padding.
class CSSubActionHandler {
public:
    CSSubActionHandler();
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    int pad[0x31];
};
