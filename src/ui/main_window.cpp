#include "main_window.h"
#include "theme.h"
#include "products_tab.h"

MainWindow::MainWindow(BakeryService& svc)
    : Fl_Double_Window(1000, 700, "Пекарня — Учет продукции"), svc_(svc) {
    color(Theme::bg);
    size_range(800, 500);

    header_ = new Fl_Box(0, 0, w(), Theme::HEADER);
    header_->box(FL_FLAT_BOX);
    header_->color(Theme::headerBg);

    brand_ = new Fl_Box(24, 0, 260, Theme::HEADER, "Пекарня");
    brand_->box(FL_NO_BOX);
    brand_->labelcolor(FL_WHITE);
    brand_->labelfont(Theme::fontBold);
    brand_->labelsize(20);
    brand_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    tabProducts_ = new Fl_Button(0, 0, 160, 38, "Продукты");
    tabProducts_->box(FL_RFLAT_BOX);
    tabProducts_->color(Theme::accent);
    tabProducts_->selection_color(Theme::accentHover);
    tabProducts_->labelcolor(FL_WHITE);
    tabProducts_->labelfont(Theme::fontBold);
    tabProducts_->labelsize(13);

    int contentY = Theme::HEADER;
    int contentH = h() - Theme::HEADER - Theme::STATUS;
    productsTab_ = new ProductsTab(0, contentY, w(), contentH, svc_);

    status_ = new Fl_Box(0, h() - Theme::STATUS, w(), Theme::STATUS,
                         "Готово · PostgreSQL");
    status_->box(FL_FLAT_BOX);
    status_->color(Theme::surface);
    status_->labelcolor(Theme::textMuted);
    status_->labelfont(Theme::font);
    status_->labelsize(12);
    status_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    resizable(this);
    end();
    layout();
}

void MainWindow::layout() {
    const int H = Theme::HEADER;
    const int S = Theme::STATUS;

    header_->resize(0, 0, w(), H);
    brand_->resize(24, 0, 260, H);

    int tabY = (H - 38) / 2;
    tabProducts_->resize(300, tabY, 160, 38);

    int contentY = H;
    int contentH = h() - H - S;
    productsTab_->resize(0, contentY, w(), contentH);

    status_->resize(0, h() - S, w(), S);
}

void MainWindow::resize(int X, int Y, int W, int H) {
    Fl_Double_Window::resize(X, Y, W, H);
    layout();
}

void MainWindow::tabCb(Fl_Widget*, void*) {}
