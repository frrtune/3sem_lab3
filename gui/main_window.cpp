#include <algorithm>
#include <QStringList>
#include "main_window.hpp"
#include "chart.hpp"
#include "generator.hpp"
#include <QComboBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QProgressDialog>
#include <QPushButton>
#include <QSaveFile>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <chrono>
#include <stdexcept>

namespace {
QSpinBox* spin(int low, int high, int value) {
    auto* s = new QSpinBox;
    s->setRange(low, high);
    s->setValue(value);
    return s;
}
QPushButton* button(QString text, bool primary = false) {
    auto* b = new QPushButton(text);
    if (primary)
        b->setObjectName("primary");
    return b;
}
QTableWidget* table(QStringList titles) {
    auto* t = new QTableWidget(0, titles.size());
    t->setHorizontalHeaderLabels(titles);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->verticalHeader()->hide();
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    return t;
}
QTableWidgetItem* item(QString s) {
    auto* v = new QTableWidgetItem(s);
    v->setTextAlignment(Qt::AlignCenter);
    return v;
}
template <class F> void run(QWidget* parent, F action) {
    try {
        action();
    } catch (const std::exception& e) {
        QMessageBox::warning(parent, "Проверка данных", QString::fromUtf8(e.what()));
    }
}
} // namespace

MainWindow::MainWindow() {
    setWindowTitle("ЛР3 • Оптимальное поселение в гостинице");
    resize(1080, 685);
    setStyleSheet(R"(
 QWidget {font-family:"Segoe UI","DejaVu Sans"; font-size:14px; color:#203753;}
 QWidget#window, QTabWidget::pane {background:#f1f5f8;}
 QTabWidget::pane {border:1px solid #d6e0e9;}
 QTabBar::tab {padding:10px 24px; background:#e2ebef;}
 QTabBar::tab:selected {background:#203753; color:white;}
 QLabel#title {font-size:23px; font-weight:600;}
 QLabel#summary,QLabel#status {background:#d9f1ed; color:#075d57; font-weight:bold; padding:12px; border-radius:6px;}
 QSpinBox,QComboBox {min-height:30px;}
 QPushButton {border:1px solid #b8cbd8; border-radius:5px; background:white; padding:7px;}
 QPushButton:hover {background:#e2f1f1;}
 QPushButton#primary {background:#08786f; color:white; border-color:#08786f; font-weight:600;}
 QPushButton#primary:hover {background:#096057;}
 QPushButton:disabled {color:#82919c;}
 QTableWidget {background:white;gridline-color:#e1e9ee; border:1px solid #ccdbe4;selection-background-color:#376584;selection-color:white;}
 QHeaderView::section {background:#e3edf2; padding:8px; border:none; font-weight:bold;}
 QLineEdit {background:white;color:#203753;}
 )");
    setObjectName("window");
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(14);
    auto* header = new QHBoxLayout;
    auto* title = new QLabel("Размещение в гостинице");
    title->setObjectName("title");
    header->addWidget(title);
    header->addStretch();
    type_ = new QComboBox;
    type_->setObjectName("graphType");
    type_->addItems({"Неявный граф", "Списки смежности"});
    header->addWidget(type_);
    header->addSpacing(16);
    header->addWidget(new QLabel("Туристов на одну ночь"));
    guests_ = spin(1, MaxGuests, 5);
    header->addWidget(guests_);
    layout->addLayout(header);
    auto* tabs = new QTabWidget;
    tabs->addTab(inputPage(), "Подбор номеров");
    tabs->addTab(benchmarkPage(), "Сравнение алгоритмов");
    layout->addWidget(tabs);
    connect(rooms_, &QTableWidget::cellChanged, this, &MainWindow::resetResults);
    connect(guests_, &QSpinBox::valueChanged, this, &MainWindow::resetResults);
    connect(type_, &QComboBox::currentIndexChanged, this, &MainWindow::resetResults);
    connect(order_, &QComboBox::currentIndexChanged, this, &MainWindow::resetReport);
    connect(repeats_, &QSpinBox::valueChanged, this, &MainWindow::resetReport);
    connect(seed_, &QSpinBox::valueChanged, this, &MainWindow::resetReport);
    Room sample[] = {{101, 1, 1500}, {102, 2, 2500}, {103, 3, 3500}, {104, 4, 5000}};
    load(Rooms(sample, 4));
    solve();
}

QWidget* MainWindow::inputPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(16, 16, 16, 16);
    auto* body = new QHBoxLayout;
    auto* left = new QVBoxLayout;
    auto* tools = new QHBoxLayout;
    auto* insert = button("+ Номер");
    auto* remove = button("Удалить");
    auto* clear = button("Очистить");
    tools->addWidget(insert);
    tools->addWidget(remove);
    tools->addStretch();
    tools->addWidget(clear);
    left->addLayout(tools);
    rooms_ = table({"№ комнаты", "Мест", "Цена за ночь, ₽"});
    rooms_->setObjectName("rooms");
    left->addWidget(rooms_);
    left->addWidget(new QLabel("Двойной щелчок по ячейке для изменения данных"));
    body->addLayout(left, 3);
    auto* right = new QVBoxLayout;
    right->setContentsMargins(14, 0, 0, 0);
    right->addWidget(new QLabel("<b>Генерация номеров</b>"));
    auto* form = new QFormLayout;
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    count_ = spin(1, MaxRooms, 12);
    minBeds_ = spin(1, MaxGuests, 1);
    maxBeds_ = spin(1, MaxGuests, 4);
    minPrice_ = spin(1, MaxPrice, 1200);
    maxPrice_ = spin(1, MaxPrice, 5500);
    seed_ = spin(0, 1000000000, 42);
    form->addRow("Количество", count_);
    form->addRow("Мест от", minBeds_);
    form->addRow("Мест до", maxBeds_);
    form->addRow("Цена от, ₽", minPrice_);
    form->addRow("Цена до, ₽", maxPrice_);
    form->addRow("Начальное число (seed)", seed_);
    right->addLayout(form);
    auto* generate = button("Сгенерировать заново");
    right->addWidget(generate);
    right->addStretch();
    body->addLayout(right, 2);
    layout->addLayout(body, 1);
    auto* controls = new QHBoxLayout;
    method_ = new QComboBox;
    method_->setObjectName("algorithm");
    for (size_t i = 0; i < algorithms_.GetLength(); ++i)
        method_->addItem(QString::fromUtf8(algorithms_.Get(i).title));
    controls->addWidget(method_);
    controls->addWidget(new QLabel("До 200 номеров, для DFS — до 20"));
    controls->addStretch();
    auto* start = button("Подобрать номера", true);
    controls->addWidget(start);
    layout->addLayout(controls);
    summary_ = new QLabel;
    summary_->setObjectName("summary");
    layout->addWidget(summary_);
    trace_ = new QLabel;
    trace_->setWordWrap(true);
    trace_->setMaximumHeight(78);
    trace_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(trace_);
    connect(generate, &QPushButton::clicked, this, [this] {
        run(this, [this] {
            load(Generate({count_->value(), minBeds_->value(), maxBeds_->value(),
                           minPrice_->value(), maxPrice_->value(), unsigned(seed_->value())}));
        });
    });
    connect(insert, &QPushButton::clicked, this, [this] {
        if (rooms_->rowCount() >= MaxRooms) {
            QMessageBox::information(this, "Лимит", "Не более 200 номеров.");
            return;
        }
        int id = 101;
        while (true) {
            bool used = false;
            for (int i = 0; i < rooms_->rowCount(); ++i)
                if (rooms_->item(i, 0)->text().toInt() == id)
                    used = true;
            if (!used)
                break;
            ++id;
        }
        add({id, 1, 1500});
        resetResults();
        rooms_->setCurrentCell(rooms_->rowCount() - 1, 0);
        rooms_->scrollToBottom();
    });
    connect(remove, &QPushButton::clicked, this, [this] {
        if (rooms_->currentRow() < 0) {
            QMessageBox::information(this, "Удаление", "Выберите строку в таблице.");
            return;
        }
        rooms_->removeRow(rooms_->currentRow());
        resetResults();
    });
    connect(clear, &QPushButton::clicked, this, [this] { load({}); });
    connect(start, &QPushButton::clicked, this, [this] { run(this, [this] { solve(); }); });
    return page;
}

void MainWindow::add(Room r) {
    QSignalBlocker block(rooms_);
    int row = rooms_->rowCount();
    rooms_->insertRow(row);
    rooms_->setItem(row, 0, item(QString::number(r.id)));
    rooms_->setItem(row, 1, item(QString::number(r.capacity)));
    rooms_->setItem(row, 2, item(QString::number(r.price)));
}
void MainWindow::load(const Rooms& list) {
    rooms_->setRowCount(0);
    for (size_t i = 0; i < list.GetLength(); ++i)
        add(list.Get(i));
    resetResults();
}
Rooms MainWindow::read() const {
    Rooms list;
    for (int i = 0; i < rooms_->rowCount(); ++i) {
        auto value = [&](int column, int limit) {
            bool ok = false;
            int n = rooms_->item(i, column)->text().toInt(&ok);
            if (!ok || n < 1 || n > limit)
                throw std::invalid_argument(
                    QString("Строка %1, столбец «%2». Введите целое число от 1 до %3.")
                        .arg(i + 1)
                        .arg(rooms_->horizontalHeaderItem(column)->text())
                        .arg(limit)
                        .toStdString());
            return n;
        };
        list.PushBack({value(0, 2147483647), value(1, MaxGuests), value(2, MaxPrice)});
    }
    return list;
}
void MainWindow::resetResults() {
    QSignalBlocker block(rooms_);
    for (int i = 0; i < rooms_->rowCount(); ++i)
        for (int j = 0; j < 3; ++j)
            rooms_->item(i, j)->setBackground(Qt::white);
    summary_->setText("Укажите параметры и нажмите «Подобрать номера».");
    trace_->clear();
    trace_->setToolTip("");
    resetReport();
}

Representation MainWindow::representation() const {
    return type_->currentIndex() == 0 ? Representation::Implicit : Representation::Explicit;
}

void MainWindow::resetReport() {
    rows_ = Report();
    times_->setRowCount(0);
    chart_->update();
    save_->setEnabled(false);
    status_->setText("Оба метода получат одинаковые наборы номеров.");
}
void MainWindow::solve() {
    HotelSolver solver(read(), guests_->value(), representation());
    auto method = algorithms_.Get(method_->currentIndex());
    auto begin = std::chrono::steady_clock::now();
    auto result = solver.Solve(method);
    double ms =
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - begin).count();
    QString tag = QString::fromUtf8(method.search->GetName());
    QString timing = tag + "  ·  " + QString::number(ms, 'f', 6) + " мс";
    if (!result.cost) {
        summary_->setText("Недостаточно мест для всей группы.    " + timing);
        trace_->clear();
        return;
    }
    QSignalBlocker block(rooms_);
    rooms_->clearSelection();
    int left = guests_->value();
    QStringList progression;
    size_t pos = 0;
    for (int i = 0; i < rooms_->rowCount(); ++i) {
        bool chosen = pos < result.chosen.GetLength() &&
                      rooms_->item(i, 0)->text().toInt() == result.chosen.Get(pos).id;
        for (int j = 0; j < 3; ++j)
            rooms_->item(i, j)->setBackground(chosen ? QColor("#c4eee5") : QColor(Qt::white));
        if (chosen) {
            Room room = result.chosen.Get(pos++);
            left = std::max(0, left - room.capacity);
            progression << QString("№%1 → %2").arg(room.id).arg(left);
        }
    }
    summary_->setText(QString("%1 ₽    ·    Номеров: %2    ·    Мест: %3    ·    %4")
                          .arg(*result.cost)
                          .arg(pos)
                          .arg(result.capacity)
                          .arg(timing));
    QString full = progression.join("    ");
    trace_->setText(
        "Осталось разместить после выбора номера: " + progression.mid(0, 8).join("    ") +
        (pos > 8 ? "    … (наведите курсор)" : ""));
    trace_->setToolTip(full);
}

QWidget* MainWindow::benchmarkPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->addWidget(new QLabel("Для каждой точки берутся первые k номеров из таблицы. Размер "
                                 "группы фиксирован. Максимум — 20 номеров."));
    auto* controls = new QHBoxLayout;
    order_ = new QComboBox;
    order_->setObjectName("order");
    order_->addItems(
        {"Как в таблице", "Случайный", "По возрастанию вместимости", "По убыванию вместимости"});
    controls->addWidget(new QLabel("Порядок"));
    controls->addWidget(order_);
    controls->addSpacing(10);
    repeats_ = spin(1, 10, 3);
    controls->addWidget(new QLabel("Повторов"));
    controls->addWidget(repeats_);
    auto* start = button("Сравнить", true);
    controls->addWidget(start);
    controls->addStretch();
    save_ = button("Сохранить CSV");
    controls->addWidget(save_);
    layout->addLayout(controls);
    auto* views = new QHBoxLayout;
    QStringList columns{"Номера"};
    for (size_t i = 0; i < algorithms_.GetLength(); ++i)
        columns << QString::fromUtf8(algorithms_.Get(i).search->GetName()) + ", мс";
    columns << "Цена, ₽";
    times_ = table(columns);
    times_->setObjectName("times");
    times_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    times_->setMinimumWidth(400);
    chart_ = new Chart(rows_);
    views->addWidget(times_, 2);
    views->addWidget(chart_, 3);
    layout->addLayout(views, 1);
    status_ = new QLabel;
    status_->setObjectName("status");
    layout->addWidget(status_);
    connect(start, &QPushButton::clicked, this, [this] { run(this, [this] { compare(); }); });
    connect(save_, &QPushButton::clicked, this, [this] { run(this, [this] { exportCsv(); }); });
    return page;
}

void MainWindow::compare() {
    auto list = read();
    int n = int(list.GetLength());
    if (n < 1 || n > MaxDfsRooms)
        throw std::invalid_argument("Для сравнения нужно от 1 до 20 номеров.");
    QProgressDialog progress("Сравнение алгоритмов", "Отмена", 0, n, this);
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(200);
    Report report;
    Rooms prefix;
    for (int i = 0; i < n; ++i) {
        prefix.PushBack(list.Get(i));
        report.PushBack(Compare(prefix, guests_->value(), repeats_->value(), algorithms_,
                                representation(), RoomOrder(order_->currentIndex()),
                                unsigned(seed_->value())));
        progress.setValue(i + 1);
        if (progress.wasCanceled())
            return;
    }
    rows_ = report;
    times_->setRowCount(n);
    for (int i = 0; i < n; ++i) {
        auto row = rows_.Get(i);
        times_->setItem(i, 0, item(QString::number(row.rooms)));
        for (size_t j = 0; j < row.measurements.GetLength(); ++j)
            times_->setItem(i, int(j) + 1,
                            item(QString::number(row.measurements.Get(j).averageMs, 'g', 4)));
        times_->setItem(i, times_->columnCount() - 1,
                        item(row.cost ? QString::number(*row.cost) : "—"));
    }
    status_->setText(
        QString(
            "Результаты совпали для всех наборов. Повторов: %1. Прочерк означает нехватку мест.")
            .arg(repeats_->value()));
    chart_->update();
    save_->setEnabled(true);
}

void MainWindow::exportCsv() {
    QString file =
        QFileDialog::getSaveFileName(this, "Сохранить результаты", "benchmark.csv", "CSV (*.csv)");
    if (file.isEmpty())
        return;
    if (!file.endsWith(".csv", Qt::CaseInsensitive))
        file += ".csv";
    QSaveFile out(file);
    auto data = QByteArray::fromStdString(ToCsv(rows_));
    if (!out.open(QIODevice::WriteOnly) || out.write(data) != data.size() || !out.commit())
        throw std::runtime_error("Не удалось сохранить CSV.");
    status_->setText("Файл CSV сохранён.");
}
