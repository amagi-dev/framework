#include "0_core/core.hpp"
#include <SDL3/SDL_log.h>

namespace core
{
    void PrintLog(void* data)
    {
        // SDL_SetLogPriorities(SDL_LOG_PRIORITY_TRACE);
        if(data == NULL)
        {
            SDL_Log("%s",SDL_GetError());
            // SDL_LogError(SDL_LOG_PRIORITY_TRACE,NULL);
        }
    }
}

