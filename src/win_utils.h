#pragma once


typedef unsigned __stdcall ClickerFunc(void*);

int SpawnClickerThread(int* state, ClickerFunc* f);
void SimulateMouseClick();
void ThreadStartSection();
void ThreadEndSection();
void PlatformSleep(int ms);