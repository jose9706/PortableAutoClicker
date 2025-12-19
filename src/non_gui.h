#pragma once
#include <stdbool.h>


#define DEFAULT_INTERVAL_MS 500
//----------------------------------------------------------------------------------
// Structures
//----------------------------------------------------------------------------------

typedef struct State
{
    bool mainToggleActive;
    bool programAlive;
    int clickCount;
    long clickIntervalMs;  // Cached interval in milliseconds
    long delayedClickIntervalMs;  // Cached interval in milliseconds
    long maxClicks;
} State, * pState;

extern State state;

void InitClicker(void);