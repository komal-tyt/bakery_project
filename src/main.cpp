#include "ui/main_window.h"
#include "repository/db_manager.h"
#include "repository/bakery_repository.h"
#include "service/bakery_service.h"
#include <FL/Fl.H>
#include <iostream>
#include <cstdlib>

int main(int argc, char** argv) {
    const char* host = std::getenv("DB_HOST") ? std::getenv("DB_HOST") : "localhost";
    const char* db   = std::getenv("DB_NAME") ? std::getenv("DB_NAME") : "bakery_db";
    const char* user = std::getenv("DB_USER") ? std::getenv("DB_USER") : "postgres";
    const char* pass = std::getenv("DB_PASS") ? std::getenv("DB_PASS") : "postgres";

    std::string connStr = "host=" + std::string(host) +
                          " dbname=" + std::string(db) +
                          " user=" + std::string(user) +
                          " password=" + std::string(pass);

    try {
        DBManager::instance().connect(connStr);

        DBManager::instance().initializeSchema("init.sql");

    } catch (const std::exception& e) {
        std::cerr << "Ошибка БД: " << e.what() << "\n";
        return 1;
    }

    BakeryRepository repo;
    BakeryService service(repo);

    MainWindow win(service);
    win.show();

    return Fl::run();
}
