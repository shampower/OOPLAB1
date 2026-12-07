#pragma once

#ifdef RPG_BUILD_DLL
    #define RPG_API __declspec(dllexport)
#elif defined(RPG_USE_DLL)
    #define RPG_API __declspec(dllimport)
#else
    #define RPG_API
#endif