#include "gui.h"
#include "utils.h"
#include <stdio.h>

InputBox MinInputBox = {
    .EditMode = false, .Text = "Mins", .DefaultText = "Mins", .Rect = {80, 72, 64, 24} };

InputBox SecondsInputBox = {
    .EditMode = false, .Text = "Seconds", .DefaultText = "Seconds", .Rect = {144, 72, 84, 24} };

InputBox MsInputBox = {
    .EditMode = false, .Text = "Ms", .DefaultText = "Ms", .Rect = {228, 72, 60, 24} };

InputBox DelayRandomMsInputBox = {
    .EditMode = false, .Text = "+- Ms", .DefaultText = "+- Ms", .Rect = {320, 72, 120, 24} };

InputBox StopAfterXClickInputBox = {
    .EditMode = false, .Text = "0", .DefaultText = "0",.Rect = {80, 216, 120, 24} };

InputBox DelayMinsInputBox = {
    .EditMode = false, .Text = "Mins", .DefaultText = "Mins", .Rect = {320, 144, 64, 24} };

InputBox DelaySecondsInputBox = {
    .EditMode = false, .Text = "Seconds", .DefaultText = "Seconds", .Rect = {384, 144, 84, 24} };

InputBox DelayMsInputBox = {
    .EditMode = false, .Text = "Ms", .DefaultText = "Ms", .Rect = {468, 144, 40, 24} };

Rectangle layoutRecs[5] = {
    {80, 48, 120, 24},    // Label: Label002
    {80, 120, 88, 24},    // Toggle: Toggle003
    {320, 48, 120, 24},   // Label: Label006
    {80, 192, 180, 24},   // Label: Label009
    {320, 120, 120, 24},  // Label: Label011
};

void UpdateIntervalTime()
{
    long msValue = 0;
    long secondsValue = 0;
    long minutesValue = 0;
    state.clickIntervalMs = 0;
    if (IsGetNumber(MsInputBox.Text, &msValue))
    {
        state.clickIntervalMs += msValue;
    }

    if (IsGetNumber(SecondsInputBox.Text, &secondsValue))
    {
        state.clickIntervalMs += secondsValue * 1000;
    }

    if (IsGetNumber(MinInputBox.Text, &minutesValue))
    {
        state.clickIntervalMs += minutesValue * 60 * 1000;
    }

    if (state.clickIntervalMs < SMALLEST_INTERVAL_MS)
    {
        TraceLog(LOG_WARNING, "Click interval is too small. Smallest allowed is 100ms.\n");
        state.clickIntervalMs = DEFAULT_INTERVAL_MS;
    }
}

void UpdateDelayedStart()
{
    long msValue = 0;
    long secondsValue = 0;
    long minutesValue = 0;
    state.delayedClickIntervalMs = 0;
    if (IsGetNumber(DelayMsInputBox.Text, &msValue))
    {
        state.delayedClickIntervalMs += msValue;
    }

    if (IsGetNumber(DelaySecondsInputBox.Text, &secondsValue))
    {
        state.delayedClickIntervalMs += secondsValue * 1000;
    }

    if (IsGetNumber(DelayMinsInputBox.Text, &minutesValue))
    {
        state.delayedClickIntervalMs += minutesValue * 60 * 1000;
    }

    if (state.delayedClickIntervalMs < SMALLEST_INTERVAL_MS)
    {
        TraceLog(LOG_WARNING, "Click interval is too small. Smallest allowed is 100ms.\n");
        state.delayedClickIntervalMs = 0;
    }
}

void UpdateMaxClicks()
{
    long maxClicks = 0;
    if (IsGetNumber(StopAfterXClickInputBox.Text, &maxClicks))
    {
        state.maxClicks = maxClicks;
    }
    else
    {
        state.maxClicks = 0;
    }
}

void StartButtonHandler()
{
    state.mainToggleActive = !state.mainToggleActive;
    if (state.mainToggleActive)
    {
        TraceLog(LOG_INFO, "Auto-clicker started!");
        state.clickCount = 0;

        // We will update interval time when user presses start.
        UpdateIntervalTime();
        UpdateDelayedStart();
        UpdateMaxClicks();
    }
    else
    {
        TraceLog(LOG_INFO, "Auto-clicker stopped. Total clicks: %d",
            state.clickCount);

        state.clickIntervalMs = DEFAULT_INTERVAL_MS;
    }
}

void DrawLabels()
{
    GuiLabel(layoutRecs[0], "Interval");
    GuiLabel(layoutRecs[2], "Random delay");
    GuiLabel(layoutRecs[3], "Stop after X clicks");
    GuiLabel(layoutRecs[4], "Start Delay");
}

void TextBoxHandler(InputBox* box)
{
    box->EditMode = !box->EditMode;
    if (!box->EditMode)
    {
        if (box->Text[0] != '\0')
        {
            long num = 0;
            if (!IsGetNumber(box->Text, &num))
            {
                strcpy(&box->Text, box->DefaultText);
            }
        }
        else
        {
            strcpy(&box->Text, box->DefaultText);
        }
    }
    else
    {
        box->Text[0] = '\0';
    }
}

void DrawAndProcessIntervalBoxes()
{
    if (GuiTextBox(MinInputBox.Rect, MinInputBox.Text, TEXT_SIZE,
        MinInputBox.EditMode))
    {
        TextBoxHandler(&MinInputBox);
    }

    if (GuiTextBox(SecondsInputBox.Rect, SecondsInputBox.Text, TEXT_SIZE,
        SecondsInputBox.EditMode))
    {
        TextBoxHandler(&SecondsInputBox);
    }

    if (GuiTextBox(MsInputBox.Rect, MsInputBox.Text, TEXT_SIZE,
        MsInputBox.EditMode))
    {
        TextBoxHandler(&MsInputBox);
    }
}

void DrawAndProcessDelayStartIntervalBoxes()
{
    if (GuiTextBox(DelayMinsInputBox.Rect, DelayMinsInputBox.Text, TEXT_SIZE,
        DelayMinsInputBox.EditMode))
    {
        TextBoxHandler(&DelayMinsInputBox);
    }
    if (GuiTextBox(DelaySecondsInputBox.Rect, DelaySecondsInputBox.Text,
        TEXT_SIZE, DelaySecondsInputBox.EditMode))
    {
        TextBoxHandler(&DelaySecondsInputBox);
    }
    if (GuiTextBox(DelayMsInputBox.Rect, DelayMsInputBox.Text, TEXT_SIZE,
        DelayMsInputBox.EditMode))
    {
        TextBoxHandler(&DelayMsInputBox);
    }
}

static void DrawAndProcessMainButton()
{
    if (GuiButton(layoutRecs[1], state.mainToggleActive ? "Stop" : "Start"))
    {
        StartButtonHandler();
    }
}

static void DrawCurrentInterval()
{
    char text[64];
    if (state.mainToggleActive)
    {
        snprintf(text, sizeof(text), "Clicking every: %ld ms", state.clickIntervalMs);
    }
    else
    {
        snprintf(text, sizeof(text), "Waiting for start...");
    }

    GuiLabel((Rectangle){176, 120, 140, 24}, text);
}

void GuiDraw()
{
    ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
    DrawLabels();
    DrawAndProcessMainButton();
    DrawCurrentInterval();
    DrawAndProcessIntervalBoxes();
    DrawAndProcessDelayStartIntervalBoxes();

    if (GuiTextBox(StopAfterXClickInputBox.Rect, StopAfterXClickInputBox.Text,
        TEXT_SIZE, StopAfterXClickInputBox.EditMode))
    {
        TextBoxHandler(&StopAfterXClickInputBox);
    }

    if (GuiTextBox(DelayRandomMsInputBox.Rect, DelayRandomMsInputBox.Text,
        TEXT_SIZE, DelayRandomMsInputBox.EditMode))
    {
        TextBoxHandler(&DelayRandomMsInputBox);
    }

}