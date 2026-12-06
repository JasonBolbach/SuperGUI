// UserForm.h - YOUR code for the form. The Form Designer wrote this file once and never changes it again.
// The controls and their layout are in UserForm.designer.h (regenerated every time: do not edit that one).
//
// In your sketch:
//     #include "UserForm.h"
//     UserForm ui(&lcd, &Enc, &BtnA, &BtnB);   // lcd: your display; Enc, BtnA, BtnB: your encoder and two buttons
//     (touch screen: add a SuperTouch as the last argument, UserForm ui(&lcd, &Enc, &BtnA, &BtnB, &touch);)
//     setup():  ui.Show();                          // draws the form
//     loop():   ui.Service();                       // focus, editing and the handlers below
#pragma once
#include "UserForm.designer.h"

class UserForm : public UserFormBase {
public:
    UserForm(lgfx::LovyanGFX* dst, SuperEncoder* enc, SuperButton* btnA, SuperButton* btnB, SuperTouch* touch = nullptr) : UserFormBase(dst, enc, btnA, btnB, touch) {
        // Your start-up code: set initial values, e.g. lblTitle.ColFg = 0xFFE0.

        // Settings for EVERY control at once (SuperForm). Uncomment what you need:
        // Form.SetAbort(Quitting);                    // bool Quitting(): return true to cancel a running edit (e.g. the window was closed)
        // Form.ApplyTheme(SuperTheme::Dark());        // one theme for all controls (sizes can change: clear the screen and Show() afterwards)
        // Form.SetBorderStyle(SuperControl::BORDER_SLEEK);   // one border style for all controls
        // Form.SetEnabled(false);                     // enable / dim every control
        // Form.ForEach([](SuperControl* c, void*) { c->SetPadding(4); });   // anything else: your own function for every control
    }

protected:
    void tabMain_Change() override {
        // tabMain: the cursor moved to another tab: tabMain.GetCursor() is its index.
    }
    void tabMain_Accept() override {
        // tabMain: a tab was chosen: tabMain.GetSelected() is its index (show that page). The page (control group) of that tab is already shown.
    }
};
