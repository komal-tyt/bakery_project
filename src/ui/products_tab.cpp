#include "products_tab.h"
#include "theme.h"
#include "dialogs.h"
#include <FL/fl_ask.H>

ProductsTab::ProductsTab(int X, int Y, int W, int H, BakeryService& svc)
    : Fl_Group(X, Y, W, H), svc_(svc) {

    addBtn_ = Theme::primary(0, 0, Theme::BTN_W, Theme::BTN_H, "+ Продукт");
    deleteBtn_ = Theme::secondary(0, 0, Theme::BTN_W, Theme::BTN_H, "Удалить");

    addBtn_->callback(addCb, this);
    deleteBtn_->callback(deleteCb, this);

    table_ = new DataTable(0, 0, 100, 100);
    table_->setup({"ID", "Название", "Категория", "Цена (руб)"}, {1, 5, 3, 2});
    table_->setBadgeColumn(2, {
        {"Хлеб", Theme::success},
        {"Выпечка", Theme::accent},
        {"Сладость", Theme::danger}
    });

    end();
    layout();
    reload();
}

void ProductsTab::reload() {
    try {
        auto products = svc_.getProducts();
        std::vector<std::vector<std::string>> data;
        std::vector<long> ids;

        int displayIndex = 1;

        for (const auto& p : products) {
            data.push_back(std::vector<std::string>{
                std::to_string(displayIndex),
                p.name(),
                p.categoryStr(),
                std::to_string(p.price())
            });
            ids.push_back(p.id());
            displayIndex++;
        }
        table_->setRows(data, ids);
    } catch (const std::exception& e) {
        fl_alert("Ошибка БД: %s", e.what());
    }
}


void ProductsTab::doAdd() {
    auto* d = new ProductDialog([this](const std::string& name, int cat, double price){
        try {
            svc_.createProduct(name, cat, price);
            reload();
        } catch (std::exception& e) { fl_alert("Ошибка: %s", e.what()); }
    });
    d->show(); while (d->shown()) Fl::wait(); delete d;
}

void ProductsTab::doDelete(const std::vector<long>& ids) {
    if (ids.empty()) return;

    std::string msg = "Удалить выбранные продукты (" + std::to_string(ids.size()) + " шт.)?";
    if (fl_choice("%s", "Нет", "Да", nullptr, msg.c_str()) != 1)
        return;

    try {
        for (long id : ids) {
            svc_.removeProduct(id);
        }
        reload();
    } catch (const std::exception& e) {
        fl_alert("Ошибка: %s", e.what());
    }
}

void ProductsTab::layout() {
    const int pad = Theme::PAD;
    const int gap = Theme::GAP;
    const int bh = Theme::BTN_H;
    const int bw = Theme::BTN_W;

    int rightEdge = x() + w() - pad;
    addBtn_->resize(rightEdge - bw, y() + pad, bw, bh);
    deleteBtn_->resize(rightEdge - bw - gap - bw, y() + pad, bw, bh);

    int tableY = y() + pad + bh + 16;
    int tableH = h() - (tableY - y()) - pad;
    if (tableH < 80) tableH = 80;
    table_->resize(x() + pad, tableY, w() - 2 * pad, tableH);
}

void ProductsTab::addCb(Fl_Widget*, void* v) {
    static_cast<ProductsTab*>(v)->doAdd();
}

void ProductsTab::deleteCb(Fl_Widget*, void* v) {
    auto* t = static_cast<ProductsTab*>(v);
    auto ids = t->table_->selectedIds();

    if (ids.empty()) {
        fl_alert("Выберите хотя бы один продукт");
        return;
    }
    t->doDelete(ids);
}
