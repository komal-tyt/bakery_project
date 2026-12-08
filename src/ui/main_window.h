#pragma once
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include "../service/bakery_service.h"

class ProductsTab;

class MainWindow : public Fl_Double_Window {
public:
    MainWindow(BakeryService& svc);

private:
    BakeryService& svc_;
    Fl_Box* header_;
    Fl_Box* brand_;
    Fl_Box* status_;
    Fl_Button* tabProducts_;
    ProductsTab* productsTab_;

    void layout();
    void resize(int X, int Y, int W, int H) override;

    static void tabCb(Fl_Widget*, void*);
};
