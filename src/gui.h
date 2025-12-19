#pragma once
#include <stdbool.h>
#include "raylib.h"
#include "raygui.h"
#include "non_gui.h"

#define TEXT_SIZE 128
#define SMALLEST_INTERVAL_MS 100

//----------------------------------------------------------------------------------
// Structures
//----------------------------------------------------------------------------------

typedef struct InputBox
{
    char Text[TEXT_SIZE];
    char DefaultText[TEXT_SIZE];
    bool EditMode;
    Rectangle Rect;
} InputBox, * pInputBox;

//----------------------------------------------------------------------------------
// Globals
//----------------------------------------------------------------------------------

extern InputBox MinInputBox;
extern InputBox SecondsInputBox;
extern InputBox MsInputBox;
extern InputBox DelayRandomMsInputBox;
extern InputBox StopAfterXClickInputBox;
extern InputBox DelayMinsInputBox;
extern InputBox DelaySecondsInputBox;
extern InputBox DelayMsInputBox;


// Define controls rectangles
extern Rectangle layoutRecs[5];

void DrawLabels();
void TextBoxHandler(InputBox* box);
void DrawAndProcessDelayStartIntervalBoxes();
void StartButtonHandler();
void DrawAndProcessIntervalBoxes();
void GuiDraw();
void StartButtonHandler();
void UpdateIntervalTime();