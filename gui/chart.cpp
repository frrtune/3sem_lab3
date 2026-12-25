#include "chart.hpp"
#include <QPainter>
#include <algorithm>
#include <cmath>

void Chart::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), Qt::white);
    QColor ink("#203753");
    auto colorFor = [](size_t i) {
        if (i == 0)
            return QColor("#00776d");
        if (i == 1)
            return QColor("#c05126");
        return QColor::fromHsv(int(i * 137 % 360), 200, 155);
    };
    p.setPen(ink);
    if (rows_.GetLength() == 0) {
        p.drawText(rect(), Qt::AlignCenter, "Запустите сравнение для построения графика");
        return;
    }
    QRectF plot(78, 55, width() - 105, height() - 115);
    const auto& series = rows_.GetRef(0).measurements;
    int offset = 16;
    for (size_t j = 0; j < series.GetLength(); ++j) {
        p.setPen(colorFor(j));
        QString label = "●  " + QString::fromStdString(series.GetRef(j).name);
        p.drawText(offset, 25, label);
        offset += p.fontMetrics().horizontalAdvance(label) + 28;
    }
    p.setPen(ink);
    p.drawText(10, 48, "мс");
    double peak = 0.00001;
    int n = int(rows_.GetLength());
    for (int i = 0; i < n; ++i) {
        const auto& r = rows_.GetRef(i);
        for (size_t j = 0; j < series.GetLength(); ++j)
            peak = std::max(peak, r.measurements.GetRef(j).averageMs);
    }
    for (int j = 0; j <= 4; ++j) {
        double y = plot.bottom() - plot.height() * j / 4;
        p.setPen(QColor("#deE6eb"));
        p.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
        p.setPen(ink);
        p.drawText(QRectF(1, y - 12, 69, 24), Qt::AlignRight | Qt::AlignVCenter,
                   QString::number(peak * j / 4, 'g', 3));
    }
    auto x = [&](int i) {
        return plot.left() + plot.width() * (n == 1 ? 0.5 : double(i) / (n - 1));
    };
    for (int i = 0; i < n; ++i) {
        if (n > 11 && i % 2 && i != n - 1)
            continue;
        p.drawText(QRectF(x(i) - 15, plot.bottom() + 6, 30, 22), Qt::AlignCenter,
                   QString::number(i + 1));
    }
    p.drawText(QRectF(plot.left(), height() - 29, plot.width(), 22), Qt::AlignCenter,
               "Количество номеров");
    for (size_t j = 0; j < series.GetLength(); ++j) {
        QColor color = colorFor(j);
        p.setPen(QPen(color, 2.4));
        p.setBrush(color);
        QPointF prev;
        for (int i = 0; i < n; ++i) {
            const auto& row = rows_.GetRef(i);
            QPointF pos(x(i), plot.bottom() -
                                  plot.height() * row.measurements.GetRef(j).averageMs / peak);
            if (i)
                p.drawLine(prev, pos);
            p.drawEllipse(pos, 3, 3);
            prev = pos;
        }
    }
}
