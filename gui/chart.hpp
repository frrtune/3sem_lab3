#pragma once
#include "benchmark.hpp"
#include <QWidget>
#include <QColor>

class Chart : public QWidget {
    const Report& rows_;

protected:
    void paintEvent(QPaintEvent*) override;

public:
    explicit Chart(const Report& rows, QWidget* parent = nullptr) : QWidget(parent), rows_(rows) {
        setMinimumSize(420, 285);
    }
};
