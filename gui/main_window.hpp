#pragma once
#include "benchmark.hpp"
#include <QWidget>
class QTableWidget;
class QSpinBox;
class QLabel;
class QComboBox;
class QPushButton;
class Chart;

class MainWindow : public QWidget {
    QTableWidget *rooms_, *times_;
    QSpinBox *guests_, *count_, *minBeds_, *maxBeds_, *minPrice_, *maxPrice_, *seed_, *repeats_;
    QLabel *summary_, *trace_, *status_;
    QComboBox *method_, *type_, *order_;
    Algorithms algorithms_ = DefaultAlgorithms();
    Representation representation() const;
    void resetReport();
    QPushButton* save_;
    Report rows_;
    Chart* chart_;
    QWidget* inputPage();
    QWidget* benchmarkPage();
    void add(Room room);
    void load(const Rooms& list);
    Rooms read() const;
    void resetResults();
    void solve();
    void compare();
    void exportCsv();

public:
    MainWindow();
};
