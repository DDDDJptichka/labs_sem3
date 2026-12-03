#include "mainwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QComboBox>
#include <QCheckBox>
#include <QMessageBox>
#include <QTimer>
#include <QColor>
#include <QBrush>
#include <QApplication>
#include <QClipboard>
#include <QGroupBox>
#include <QVariant>
#include <QSizePolicy>
#include <QFont>

#include <stdexcept>
#include <tuple>
#include <string>

QString symbol_to_string(char32_t symbol){

    return QString::fromUcs4(&symbol, 1);

}

char32_t string_to_symbol(const QString& text){

    auto symbols = text.toUcs4();

    if (symbols.size() != 1){

        throw std::invalid_argument("Enter exactly one symbol");

    }

    return symbols[0];

}

QLabel* create_command_box(const QString& text){

    auto label = new QLabel(text);

    label->setTextFormat(Qt::PlainText);
    label->setMinimumWidth(36);
    label->setFixedHeight(34);
    label->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    label->setAlignment(Qt::AlignCenter);

    label->setStyleSheet(
        "font-size: 17px;"
        "border: 1px solid #929292;"
        "border-radius: 3px;"
        "padding-left: 8px;"
        "padding-right: 8px;"
        );

    return label;

}

QTableWidget* create_table(const QStringList& headers){

    auto table = new QTableWidget(0, headers.size());

    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->verticalHeader()->hide();

    return table;

}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent){

    setWindowTitle("Эмулятор машины Тьюринга");
    resize(1100, 750);

    auto central = new QWidget(this);
    setCentralWidget(central);

    auto layout = new QVBoxLayout(central);
    auto title = new QLabel("Эмулятор машины Тьюринга");

    title->setStyleSheet("font-size: 22px; font-weight: bold;");

    layout->addWidget(title);

    auto tape_table = new QTableWidget(1, 21);

    tape_table->verticalHeader()->hide();
    tape_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tape_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tape_table->setSelectionMode(QAbstractItemView::NoSelection);
    tape_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tape_table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tape_table->setRowHeight(0, 40);
    tape_table->setFixedHeight(75);

    layout->addWidget(tape_table);

    auto word_layout = new QHBoxLayout;
    auto word_edit = new QLineEdit;
    auto load_button = new QPushButton("Поместить на ленту");

    word_layout->addWidget(new QLabel("Слово:"));
    word_layout->addWidget(word_edit);
    word_layout->addWidget(load_button);
    layout->addLayout(word_layout);

    auto control_layout = new QHBoxLayout;
    auto start_box = new QComboBox;
    auto curr_label = new QLabel("Состояние: —");

    auto start_button = new QPushButton("Начать заново");
    auto step_button = new QPushButton("Сделать шаг");
    auto run_button = new QPushButton("Запустить");
    auto stop_button = new QPushButton("Остановить");
    auto clear_button = new QPushButton("Очистить машину");

    control_layout->addWidget(new QLabel("Начальное состояние:"));
    control_layout->addWidget(start_box);
    control_layout->addWidget(curr_label);
    control_layout->addWidget(start_button);
    control_layout->addWidget(step_button);
    control_layout->addWidget(run_button);
    control_layout->addWidget(stop_button);
    control_layout->addWidget(clear_button);

    layout->addLayout(control_layout);

    auto status = new QLabel("Добавьте состояния и переходы.");

    layout->addWidget(status);
    layout->addWidget(new QLabel("Состояния"));

    auto states_table = create_table({"Название", "Конечное"});

    layout->addWidget(states_table);

    auto state_layout = new QHBoxLayout;

    auto state_edit = new QLineEdit;
    auto final_box = new QCheckBox("Конечное");

    auto add_state_button = new QPushButton("Добавить состояние");
    auto remove_state_button = new QPushButton("Удалить состояние");

    state_edit->setPlaceholderText("Название состояния");
    state_layout->addWidget(state_edit);
    state_layout->addWidget(final_box);
    state_layout->addWidget(add_state_button);
    state_layout->addWidget(remove_state_button);
    layout->addLayout(state_layout);

    auto transitions_header = new QHBoxLayout;

    transitions_header->addWidget(new QLabel("Переходы"));
    transitions_header->addStretch();

    auto symbols_box = new QGroupBox("Специальные символы");
    auto symbols_layout = new QHBoxLayout(symbols_box);

    auto lambda_button = new QPushButton("λ");
    auto delta_button = new QPushButton("∂");

    lambda_button->setFixedWidth(45);
    delta_button->setFixedWidth(45);

    lambda_button->setToolTip("Скопировать пустой символ");
    delta_button->setToolTip("Скопировать левый маркер");

    symbols_layout->addWidget(lambda_button);
    symbols_layout->addWidget(delta_button);

    transitions_header->addWidget(symbols_box);
    layout->addLayout(transitions_header);

    connect(lambda_button, &QPushButton::clicked, this, [](){QApplication::clipboard()->setText("λ");});
    connect(delta_button, &QPushButton::clicked, this, [](){QApplication::clipboard()->setText("∂");});

    auto transitions_table = create_table({"Откуда и читать", "", "Писать, движение и куда"});

    transitions_table->horizontalHeader()->hide();
    transitions_table->setShowGrid(false);
    transitions_table->setWordWrap(false);

    transitions_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    transitions_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    transitions_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);

    transitions_table->setColumnWidth(1, 40);
    transitions_table->verticalHeader()->setDefaultSectionSize(50);

    transitions_table->setStyleSheet("QTableWidget::item { padding: 5px; }");

    layout->addWidget(transitions_table, 2);

    auto transition_layout = new QHBoxLayout;
    auto from_box = new QComboBox;
    auto to_box = new QComboBox;
    auto read_edit = new QLineEdit;
    auto write_edit = new QLineEdit;
    auto direction_box = new QComboBox;

    direction_box->addItems({"R", "L", "H"});

    read_edit->setPlaceholderText("∂, λ");
    write_edit->setPlaceholderText("∂, λ");

    auto add_transition_button = new QPushButton("Добавить переход");
    auto remove_transition_button = new QPushButton("Удалить переход");

    transition_layout->addWidget(new QLabel("Откуда:"));
    transition_layout->addWidget(from_box);

    transition_layout->addWidget(new QLabel("Читать:"));
    transition_layout->addWidget(read_edit);

    transition_layout->addWidget(new QLabel("Писать:"));
    transition_layout->addWidget(write_edit);

    transition_layout->addWidget(new QLabel("Движение:"));
    transition_layout->addWidget(direction_box);

    transition_layout->addWidget(new QLabel("Куда:"));
    transition_layout->addWidget(to_box);

    transition_layout->addWidget(add_transition_button);
    transition_layout->addWidget(remove_transition_button);

    layout->addLayout(transition_layout);

    auto timer = new QTimer(this);
    timer->setInterval(100);

    auto refresh_tape = [=, this](){

        const Tape& tape = tm.get_tape();

        size_t head = tape.get_head_pos();
        size_t first = head > 10 ? head - 10 : 0;

        for (size_t i = 0; i < 21; ++i){

            size_t pos = first + i;

            auto item = new QTableWidgetItem(symbol_to_string(tape.get_symbol(pos)));
            item->setTextAlignment(Qt::AlignCenter);

            if (pos == head){

                item->setBackground(QBrush(QColor(168, 230, 163)));
                item->setForeground(QBrush(QColor(0, 0, 0)));

            }

            tape_table->setItem(0, i, item);

            tape_table->setHorizontalHeaderItem(i, new QTableWidgetItem(QString::number(static_cast<qulonglong>(pos))));

        }

        auto curr = tm.get_curr_state();

        if (curr.has_value()){

            curr_label->setText("Состояние: " + QString::fromStdString(curr.value()));

        }
        else{

            curr_label->setText("Состояние: —");

        }

    };

    auto refresh_states = [=, this](){

        auto states = tm.get_states();

        QString old_start = start_box->currentText();
        QString old_from = from_box->currentText();
        QString old_to = to_box->currentText();

        states_table->setRowCount(states.get_length());

        start_box->clear();
        from_box->clear();
        to_box->clear();

        for (size_t i = 0; i < states.get_length(); ++i){

            QString name = QString::fromStdString(states[i].name);

            states_table->setItem(i, 0, new QTableWidgetItem(name));
            states_table->setItem(i, 1, new QTableWidgetItem(states[i].is_final ? "Да" : "Нет"));

            start_box->addItem(name);
            from_box->addItem(name);
            to_box->addItem(name);

        }

        if (start_box->findText(old_start) >= 0){

            start_box->setCurrentText(old_start);

        }

        if (from_box->findText(old_from) >= 0){

            from_box->setCurrentText(old_from);

        }

        if (to_box->findText(old_to) >= 0){

            to_box->setCurrentText(old_to);

        }

    };

    auto refresh_transitions = [=, this](){

        auto transitions = tm.get_transitions();

        transitions_table->setRowCount(transitions.get_length());

        for (size_t i = 0; i < transitions.get_length(); ++i){

            auto [from, to, cmd] = transitions[i];

            QString dir;

            if (cmd.move == Direction::R){

                dir = "R";

            }
            else if (cmd.move == Direction::L){

                dir = "L";

            }
            else{

                dir = "H";

            }

            auto left_item = new QTableWidgetItem;
            auto arrow_item = new QTableWidgetItem("→");
            auto right_item = new QTableWidgetItem;

            arrow_item->setTextAlignment(Qt::AlignCenter);

            QFont arrow_font = arrow_item->font();

            arrow_font.setPixelSize(22);
            arrow_item->setFont(arrow_font);

            left_item->setData(Qt::UserRole, QString::fromStdString(from));
            left_item->setData(Qt::UserRole + 1, QString::fromStdString(to));
            left_item->setData(Qt::UserRole + 2, symbol_to_string(cmd.read));
            left_item->setData(Qt::UserRole + 3, symbol_to_string(cmd.write));
            left_item->setData(Qt::UserRole + 4, dir);

            transitions_table->setItem(i, 0, left_item);
            transitions_table->setItem(i, 1, arrow_item);
            transitions_table->setItem(i, 2, right_item);

            auto left_widget = new QWidget;
            auto left_layout = new QHBoxLayout(left_widget);

            left_layout->setContentsMargins(0, 0, 8, 0);
            left_layout->setSpacing(6);

            left_layout->addStretch();
            left_layout->addWidget(create_command_box(QString::fromStdString(from)));
            left_layout->addWidget(create_command_box(symbol_to_string(cmd.read)));

            auto right_widget = new QWidget;
            auto right_layout = new QHBoxLayout(right_widget);

            right_layout->setContentsMargins(8, 0, 0, 0);
            right_layout->setSpacing(6);

            right_layout->addWidget(create_command_box(symbol_to_string(cmd.write)));
            right_layout->addWidget(create_command_box(dir));
            right_layout->addWidget(create_command_box(QString::fromStdString(to)));
            right_layout->addStretch();

            left_widget->setAttribute(Qt::WA_TransparentForMouseEvents);
            right_widget->setAttribute(Qt::WA_TransparentForMouseEvents);

            transitions_table->setCellWidget(i, 0, left_widget);
            transitions_table->setCellWidget(i, 2, right_widget);

        }

    };

    auto execute = [=, this](auto action){

        try{

            action();

        }
        catch (const std::exception& e){

            timer->stop();

            QMessageBox::warning(this, "Ошибка", QString::fromUtf8(e.what()));

        }
        catch (...){

            timer->stop();

            QMessageBox::warning(this, "Ошибка", "Неизвестная ошибка");

        }

    };

    connect(add_state_button, &QPushButton::clicked, this, [=, this](){

        execute([&](){

            timer->stop();

            QString name = state_edit->text().trimmed();

            if (name.isEmpty()){

                throw std::invalid_argument("Empty state name");

            }

            tm.add_state(State{name.toStdString(), final_box->isChecked()});

            state_edit->clear();
            final_box->setChecked(false);

            refresh_states();

        });

    });

    connect(remove_state_button, &QPushButton::clicked, this, [=, this](){

        execute([&](){

            timer->stop();

            int row = states_table->currentRow();

            if (row < 0){

                return;

            }

            std::string name = states_table->item(row, 0)->text().toStdString();

            tm.remove_state(name);

            refresh_states();
            refresh_transitions();
            refresh_tape();

        });

    });

    connect(add_transition_button, &QPushButton::clicked, this, [=, this](){

        execute([&](){

            timer->stop();

            std::string from = from_box->currentText().toStdString();
            std::string to = to_box->currentText().toStdString();

            char32_t read = string_to_symbol(read_edit->text());
            char32_t write = string_to_symbol(write_edit->text());

            Direction dir = Direction::H;

            if (direction_box->currentText() == "R"){

                dir = Direction::R;

            }
            else if (direction_box->currentText() == "L"){

                dir = Direction::L;

            }

            tm.add_transition(from, to, Command{read, write, dir});

            refresh_transitions();

        });

    });

    connect(remove_transition_button, &QPushButton::clicked, this, [=, this](){

        execute([&](){

            timer->stop();

            int row = transitions_table->currentRow();

            if (row < 0){

                return;

            }

            auto item = transitions_table->item(row, 0);

            std::string from = item->data(Qt::UserRole).toString().toStdString();
            std::string to = item->data(Qt::UserRole + 1).toString().toStdString();

            char32_t read = string_to_symbol(item->data(Qt::UserRole + 2).toString());
            char32_t write = string_to_symbol(item->data(Qt::UserRole + 3).toString());

            Direction dir = Direction::H;

            if (item->data(Qt::UserRole + 4).toString() == "R"){

                dir = Direction::R;

            }
            else if (item->data(Qt::UserRole + 4).toString() == "L"){

                dir = Direction::L;

            }

            tm.remove_transition(from, to, Command{read, write, dir});

            refresh_transitions();

        });

    });

    connect(load_button, &QPushButton::clicked, this, [=, this](){

        execute([&](){

            timer->stop();

            tm.load_word(word_edit->text().toStdU32String());

            refresh_tape();

            status->setText("Слово загружено.");

        });

    });

    connect(start_button, &QPushButton::clicked, this, [=, this](){

        execute([&](){

            timer->stop();

            if (start_box->currentIndex() < 0){

                throw std::invalid_argument("Select a start state");

            }

            tm.load_word(word_edit->text().toStdU32String());
            tm.set_start(start_box->currentText().toStdString());

            refresh_tape();

            status->setText("Машина готова к выполнению.");

        });

    });

    auto step = [=, this](){

        execute([&](){

            bool result = tm.make_step();

            refresh_tape();

            if (!result){

                timer->stop();

                status->setText("Машина остановилась.");

            }
            else{

                status->setText("Шаг выполнен.");

            }

        });

    };

    connect(step_button, &QPushButton::clicked, this, [=](){

        timer->stop();
        step();

    });

    connect(timer, &QTimer::timeout, this, step);

    connect(run_button, &QPushButton::clicked, this, [=, this](){

        if (!tm.get_curr_state().has_value()){

            QMessageBox::warning(this, "Ошибка", "Сначала запустите машину.");

            return;

        }

        timer->start();

        status->setText("Машина выполняется...");

    });

    connect(stop_button, &QPushButton::clicked, this, [=](){

        timer->stop();

        status->setText("Выполнение приостановлено.");

    });

    connect(clear_button, &QPushButton::clicked, this, [=, this](){

        execute([&](){

            timer->stop();

            tm.clear();

            word_edit->clear();

            refresh_states();
            refresh_transitions();
            refresh_tape();

            status->setText("Машина очищена.");

        });

    });

    refresh_states();
    refresh_transitions();
    refresh_tape();

}