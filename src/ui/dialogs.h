#pragma once
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Check_Button.H>
#include <functional>
#include <string>

class ProductDialog : public Fl_Window {
public:
    using OnSave = std::function<void(const std::string& name, int category, double price)>;

    ProductDialog(OnSave cb, const std::string& name = "", int category = 0, double price = 0.0);

private:
    static void okCb(Fl_Widget*, void*);
    OnSave onSave_;

    Fl_Input* name_ = nullptr;
    Fl_Choice* cat_ = nullptr;
    Fl_Input* price_ = nullptr;
};

class BakeBatchDialog : public Fl_Window {
public:
    using OnSave = std::function<void(long productId, int qty, int daysValid)>;

    BakeBatchDialog(OnSave cb, long productId, const std::string& productName);

private:
    static void okCb(Fl_Widget*, void*);
    OnSave onSave_;
    long productId_;

    Fl_Input* qty_ = nullptr;
    Fl_Input* days_ = nullptr;
};
