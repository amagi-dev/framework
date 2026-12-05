#include "0_core/core.hpp"


// file load to binary
inline void LoadFile(std::string *out,const char* path)
{
    size_t size = 0;
    *out = std::string((const char*)SDL_LoadFile(path,&size));

    if(size == 0)
    {
        SDL_Log("LoadFile(): Failed to load file: %s : file path : %s",SDL_GetError(),path);
        SDL_Quit();
    }
}
