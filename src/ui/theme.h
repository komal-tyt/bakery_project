#pragma once
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Return_Button.H>

namespace Theme {
    const Fl_Color bg         = fl_rgb_color(245, 245, 250);
    const Fl_Color surface    = fl_rgb_color(255, 255, 255);
    const Fl_Color textPrimary= fl_rgb_color(30, 30, 30);
    const Fl_Color textMuted  = fl_rgb_color(120, 120, 120);
    const Fl_Color border     = fl_rgb_color(220, 220, 225);
    const Fl_Color accent     = fl_rgb_color(80, 120, 220);
    const Fl_Color accentHover= fl_rgb_color(60, 100, 200);
    const Fl_Color success    = fl_rgb_color(40, 167, 69);
    const Fl_Color danger     = fl_rgb_color(220, 53, 69);
    const Fl_Color rowSelected= fl_rgb_color(230, 240, 255);
    const Fl_Color rowHover   = fl_rgb_color(248, 248, 255);
    const Fl_Color rowAlt     = fl_rgb_color(250, 250, 252);
    const Fl_Color headerBg   = fl_rgb_color(40, 50, 70);
    const Fl_Color tabInactive= fl_rgb_color(90, 100, 120);

    const Fl_Font font     = FL_HELVETICA;
    const Fl_Font fontBold = FL_HELVETICA_BOLD;

    const int BTN_W = 120;
    const int BTN_H = 40;
    const int PAD   = 20;
    const int GAP   = 10;
    const int HEADER= 60;
    const int STATUS= 28;

    Fl_Button* primary(int x, int y, int w, int h, const char* label);
    Fl_Button* secondary(int x, int y, int w, int h, const char* label);
    Fl_Button* dangerBtn(int x, int y, int w, int h, const char* label);
    Fl_Button* returnButton(int x, int y, int w, int h, const char* label);
    Fl_Input* input(int x, int y, int w, int h, const char* def = "");
    Fl_Box* fieldLabel(int x, int y, int w, const char* text);
}
