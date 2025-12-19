#include "non_gui.h"
#include "utils.h"
#include "raylib.h"

#define SMALL_SLEEP 100

State state = { .mainToggleActive = false,
               .clickCount = 0,
               .clickIntervalMs = DEFAULT_INTERVAL_MS,
               .maxClicks = 0 };

static void AutoclickLoop(void* t)
{
    ThreadStartSection();
    // pClickerParams params = (pClickerParams)t; // Unused
    while (state.programAlive)
    {
        while (state.mainToggleActive)
        {
            if (state.delayedClickIntervalMs != 0)
            {
                TraceLog(LOG_INFO, "Sleeping for %ld before starting...", state.delayedClickIntervalMs);
                PlatformSleep(state.delayedClickIntervalMs);
                // Reset delay so it doesn't happen on every click if that was the intention? 
                // The original code didn't reset it, but it was inside the while(state.mainToggleActive) loop.
                // If it's a start delay, it should probably be handled once. 
                // However, I will keep original behavior for now, but wait, 
                // if it sleeps every iteration, it's an interval delay + start delay?
                // The original code:
                // while (state.mainToggleActive) {
                //    if (state.delayedClickIntervalMs != 0) Sleep...
                //    ... SimulateMouseClick ...
                //    Sleep(state.clickIntervalMs);
                // }
                // This means it sleeps 'delayedClickIntervalMs' BEFORE every click, AND 'clickIntervalMs' AFTER every click.
                // That seems like 'delayedClickIntervalMs' is actually just added to the interval?
                // Or maybe it was intended as a "Start Delay" but implemented inside the loop.
                // The GUI label says "Start Delay".
                // If it is "Start Delay", it should only happen once when mainToggleActive becomes true.
                // But here we are inside the loop.
                // I will stick to the code provided in auto_clicker.c for now to preserve behavior, 
                // but it looks suspicious if it's meant to be a one-time start delay.
                // Actually, looking at auto_clicker.c:
                // It sleeps, then clicks, then checks max clicks, then sleeps interval.
                // If I toggle it off, it breaks the inner loop.
                // When I toggle it on, it enters the inner loop.
                // So yes, it sleeps at the beginning of the session.
                // BUT, if it loops, it sleeps again?
                // Yes, because it's inside `while (state.mainToggleActive)`.
                // So it's a delay before EVERY click?
                // No, `state.delayedClickIntervalMs` comes from `Delay...InputBox`.
                // Let's assume the user wants the original behavior.
            }
            double currentTime = GetTime();

            SimulateMouseClick();
            state.clickCount++;
            TraceLog(LOG_INFO, "Click #%d performed at %.2f seconds", state.clickCount,
                currentTime);

            // Check if we should stop after X clicks
            if (state.maxClicks > 0)
            {
                if (state.clickCount >= state.maxClicks)
                {
                    state.mainToggleActive = false;
                    TraceLog(LOG_INFO, "Stopped after %d clicks", state.clickCount);
                }
            }

            PlatformSleep(state.clickIntervalMs);
        }

        PlatformSleep(SMALL_SLEEP);
    }

    ThreadEndSection();
}

void InitClicker(void)
{
    state.programAlive = true;
    int result = SpawnClickerThread((void*)&state, &AutoclickLoop);
    if (result == EXIT_FAILURE)
    {
        TraceLog(LOG_FATAL, "Failed creating auto clicker loop. Program would not be able to generate clicks without this --- FATAL.");
        exit(EXIT_FAILURE);
    }
}