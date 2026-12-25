#include "main_window.hpp"
#include <QApplication>
#include <QPushButton>
#include <QTableWidget>
#include <QTabWidget>
#include <QComboBox>
#include <QLabel>
#include <stdexcept>

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    auto click = [&](QString label) {
        for (auto* b : window.findChildren<QPushButton*>())
            if (b->text() == label) {
                b->click();
                app.processEvents();
                return;
            }
        throw std::logic_error("Button missing");
    };
    auto* rooms = window.findChild<QTableWidget*>("rooms");
    auto* times = window.findChild<QTableWidget*>("times");
    auto* summary = window.findChild<QLabel*>("summary");
    auto* tabs = window.findChild<QTabWidget*>();
    app.processEvents();
    if (!summary->text().contains("6000"))
        return 1;
    window.findChild<QComboBox*>("graphType")->setCurrentIndex(1);
    window.findChild<QComboBox*>("algorithm")->setCurrentIndex(1);
    click("Подобрать номера");
    if (!summary->text().contains("6000"))
        return 2;
    tabs->setCurrentIndex(1);
    window.findChild<QComboBox*>("order")->setCurrentIndex(3);
    click("Сравнить");
    if (times->rowCount() != 4 || times->item(3, 3)->text() != "6000")
        return 3;
    tabs->setCurrentIndex(0);
    click("Очистить");
    click("+ Номер");
    if (rooms->rowCount() != 1 || times->rowCount() != 0)
        return 4;
    rooms->item(0, 1)->setText("5");
    click("Подобрать номера");
    if (!summary->text().contains("1500"))
        return 5;
    click("Сгенерировать заново");
    if (rooms->rowCount() != 12)
        return 6;
    click("Подобрать номера");
    tabs->setCurrentIndex(1);
    click("Сравнить");
    return times->rowCount() == 12 ? 0 : 7;
}
