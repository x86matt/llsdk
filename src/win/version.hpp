#pragma once

#if (defined(LLSDK_WIN10) + defined(LLSDK_21H2) + defined(LLSDK_22H2) + defined(LLSDK_23H2) + defined(LLSDK_24H2) + \
     defined(LLSDK_25H2) + defined(LLSDK_26H2)) > 1
#error "llsdk: define only one LLSDK_ windows version"
#endif

#if defined(LLSDK_WIN10)
#define LLSDK_BUILD 19045
#elif defined(LLSDK_21H2)
#define LLSDK_BUILD 22000
#elif defined(LLSDK_22H2)
#define LLSDK_BUILD 22621
#elif defined(LLSDK_23H2)
#define LLSDK_BUILD 22631
#elif defined(LLSDK_24H2)
#define LLSDK_BUILD 26100
#elif defined(LLSDK_25H2)
#define LLSDK_BUILD 26200
#elif defined(LLSDK_26H2)
#define LLSDK_BUILD 26300
#else
#define LLSDK_BUILD 0
#endif
