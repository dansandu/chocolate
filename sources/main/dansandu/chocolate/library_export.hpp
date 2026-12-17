#pragma once
#if defined(_WIN32)
#if defined(DANSANDU_CHOCOLATE_BUILDING)
#define DANSANDU_CHOCOLATE_EXPORT __declspec(dllexport)
#else
#define DANSANDU_CHOCOLATE_EXPORT __declspec(dllimport)
#endif
#else
#define DANSANDU_CHOCOLATE_EXPORT __attribute__((visibility("default")))
#endif
