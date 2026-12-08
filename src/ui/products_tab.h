#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Button.H>
#include "../service/bakery_service.h"
#include "data_table.h"

class ProductsTab : public Fl_Group {
public:
    ProductsTab(int X, int Y, int W, int H, BakeryService& svc);
    void reload();

private:
    BakeryService& svc_;
    Fl_Button* addBtn_ = nullptr;
    Fl_Button* deleteBtn_ = nullptr;
    DataTable* table_ = nullptr;

    static void addCb(Fl_Widget*, void*);
    static void deleteCb(Fl_Widget*, void*);

    void doAdd();
    void doDelete(const std::vector<long>& ids);
    void layout();

};
