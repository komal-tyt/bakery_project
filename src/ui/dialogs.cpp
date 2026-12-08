#include "dialogs.h"
#include "theme.h"
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>
#include <cstring>
#include <cstdlib>

namespace {

    void header(Fl_Window* w, const char* title) {
        const int HDR = 56;
        auto h = new Fl_Box(0, 0, w->w(), HDR);
        h->box(FL_FLAT_BOX);
        h->color(Theme::surface);

        auto t = new Fl_Box(24, 0, w->w() - 48, HDR, title);
        t->box(FL_NO_BOX);
        t->labelcolor(Theme::textPrimary);
        t->labelfont(Theme::fontBold);
        t->labelsize(16);
        t->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

        auto sep = new Fl_Box(0, HDR, w->w(), 1);
        sep->box(FL_FLAT_BOX);
        sep->color(Theme::border);
    }

    void footer(Fl_Window* w, Fl_Callback* ok, void* self) {
        const int H = 60;
        int y = w->h() - H;
        auto sep = new Fl_Box(0, y, w->w(), 1);
        sep->box(FL_FLAT_BOX);
        sep->color(Theme::border);

        auto cancel = Theme::secondary(
            w->w() - 24 - Theme::BTN_W - Theme::GAP - Theme::BTN_W,
            y + 11, Theme::BTN_W, Theme::BTN_H, "Отмена");
        cancel->callback([](Fl_Widget*, void* v) {
            static_cast<Fl_Window*>(v)->hide();
        }, w);

        auto okBtn = Theme::returnButton(
            w->w() - 24 - Theme::BTN_W,
            y + 11, Theme::BTN_W, Theme::BTN_H, "Сохранить");
        okBtn->callback(ok, self);
        w->end();
    }

    void lockSize(Fl_Window* w) {
        w->size_range(w->w(), w->h(), w->w(), w->h());
        w->resizable(nullptr);
    }

}

ProductDialog::ProductDialog(OnSave cb, const std::string& name, int category, double price)
    : Fl_Window(440, 380, name.empty() ? "Новый продукт" : "Редактирование продукта"),
      onSave_(std::move(cb)) {
    set_modal();
    color(Theme::bg);

    header(this, name.empty() ? "Новый продукт" : "Редактирование продукта");

    int x = 24, w = 440 - 48, y = 84;

    Theme::fieldLabel(x, y, w, "Название продукта");
    y += 20;
    name_ = Theme::input(x, y, w, 40, name.c_str());
    y += 40 + 16;

    Theme::fieldLabel(x, y, w, "Категория");
    y += 20;
    cat_ = new Fl_Choice(x, y, w, 40);
    cat_->add("Хлеб|Выпечка|Сладость|Напиток");
    cat_->value(category >= 0 && category < cat_->size() ? category : 0);
    y += 40 + 16;

    Theme::fieldLabel(x, y, w, "Цена (руб.)");
    y += 20;

    char buf[32];
    snprintf(buf, sizeof(buf), "%.2f", price);
    price_ = Theme::input(x, y, w, 40, price > 0 ? buf : "");
    y += 40;

    footer(this, okCb, this);
    lockSize(this);
}

void ProductDialog::okCb(Fl_Widget*, void* v) {
    auto* d = static_cast<ProductDialog*>(v);

    if (!d->name_->value()[0]) {
        fl_alert("Введите название продукта");
        return;
    }

    if (!d->price_->value()[0]) {
        fl_alert("Введите цену");
        return;
    }

    double price = std::atof(d->price_->value());
    if (price < 0.0) {
        fl_alert("Цена не может быть отрицательной");
        return;
    }

    d->onSave_(d->name_->value(), d->cat_->value(), price);
    d->hide();
}


BakeBatchDialog::BakeBatchDialog(OnSave cb, long productId, const std::string& productName)
    : Fl_Window(440, 320, "Выпечь партию"),
      onSave_(std::move(cb)), productId_(productId) {
    set_modal();
    color(Theme::bg);

    header(this, "Новая партия");

    int x = 24, w = 440 - 48, y = 84;

    Theme::fieldLabel(x, y, w, "Продукт");
    y += 20;
    auto nameBox = new Fl_Box(FL_DOWN_BOX, x, y, w, 40, productName.c_str());
    nameBox->box(FL_DOWN_BOX);
    nameBox->color(Theme::surface);
    nameBox->labelcolor(Theme::textPrimary);
    nameBox->labelfont(Theme::font);
    nameBox->labelsize(13);
    nameBox->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    y += 40 + 16;

    Theme::fieldLabel(x, y, w, "Количество (шт.)");
    y += 20;
    qty_ = Theme::input(x, y, w, 40, "10");
    y += 40 + 16;

    Theme::fieldLabel(x, y, w, "Срок годности (дней)");
    y += 20;
    days_ = Theme::input(x, y, w, 40, "3");
    y += 40;

    footer(this, okCb, this);
    lockSize(this);
}

void BakeBatchDialog::okCb(Fl_Widget*, void* v) {
    auto* d = static_cast<BakeBatchDialog*>(v);

    if (!d->qty_->value()[0]) {
        fl_alert("Введите количество");
        return;
    }
    if (!d->days_->value()[0]) {
        fl_alert("Введите срок годности");
        return;
    }

    int qty = std::atoi(d->qty_->value());
    int days = std::atoi(d->days_->value());

    if (qty <= 0) {
        fl_alert("Количество должно быть больше нуля");
        return;
    }
    if (days <= 0) {
        fl_alert("Срок годности должен быть больше нуля");
        return;
    }

    d->onSave_(d->productId_, qty, days);
    d->hide();
}
