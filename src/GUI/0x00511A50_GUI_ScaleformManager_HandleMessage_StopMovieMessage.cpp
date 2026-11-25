// Candidate for 0x00511A50 GUI::ScaleformManager::HandleMessage_StopMovieMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"
#include "StopMovieMessage.h"

// FUNCTION: 0x00511A50
bool GUI::ScaleformManager::HandleMessage_StopMovieMessage(const ::StopMovieMessage& message) {
    StopMovie(message.text);
    return true;
}