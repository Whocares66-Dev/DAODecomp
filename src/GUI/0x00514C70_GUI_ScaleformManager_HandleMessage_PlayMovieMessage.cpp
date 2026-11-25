// Candidate for 0x00514C70 GUI::ScaleformManager::HandleMessage_PlayMovieMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"
#include "PlayMovieMessage.h"

// FUNCTION: 0x00514C70
bool GUI::ScaleformManager::HandleMessage_PlayMovieMessage(const ::PlayMovieMessage& message) {
    OpenMovie(-1, message.movieName, -1, 0);
    return true;
}