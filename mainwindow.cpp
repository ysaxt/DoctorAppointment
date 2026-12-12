#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QDateTime>
#include <QLocale>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setStyleSheet(styleSheet() + R"(
    QMessageBox {
        background-color: #FFFFFF;
    }

    QMessageBox QLabel {
        color: #172B43;
        font-size: 14px;
    }

    QMessageBox QPushButton {
        background-color: #0759EF;
        color: #FFFFFF;
        border: none;
        border-radius: 0px;
        min-width: 90px;
        padding: 8px 16px;
    }

    QMessageBox QPushButton:hover {
        background-color: #0048CC;
    }
)");

    // Настройка даты рождения
    ui->birthDateEdit->setMaximumDate(QDate::currentDate());
    ui->birthDateEdit->setMinimumDate(QDate(1900, 1, 1));

    // Настройка даты и времени приёма
    ui->appointmentDateEdit->setMinimumDate(QDate::currentDate());
    ui->appointmentTimeEdit->setTimeRange(QTime(8, 0), QTime(18, 0));

    // Русская локализация календарей
    ui->birthDateEdit->setLocale(QLocale(QLocale::Russian));
    ui->appointmentDateEdit->setLocale(QLocale(QLocale::Russian));

    // Подключение кнопок
    connect(ui->submitButton, &QPushButton::clicked,
            this, &MainWindow::submitAppointment);

    connect(ui->clearButton, &QPushButton::clicked,
            this, &MainWindow::clearForm);

    clearForm();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::submitAppointment()
{
    QString name = ui->nameEdit->text().simplified();
    QString phone = ui->phoneEdit->text();

    // Проверка ФИО
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Введите ФИО пациента.");
        return;
    }

    // Проверка номера телефона
    if (!ui->phoneEdit->hasAcceptableInput())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Введите номер телефона полностью.");
        return;
    }

    // Проверка выбранного специалиста
    if (ui->doctorComboBox->currentIndex() == 0)
    {
        QMessageBox::warning(this, "Ошибка",
                             "Выберите специалиста.");
        return;
    }

    QDateTime appointment(
        ui->appointmentDateEdit->date(),
        ui->appointmentTimeEdit->time()
        );

    // Проверка даты и времени
    if (appointment <= QDateTime::currentDateTime())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Выберите будущую дату и время приёма.");
        return;
    }

    // Формирование подтверждения
    QString result =
        "Запись успешно оформлена!\n\n"
        "Пациент: " + name +
        "\nДата рождения: " +
        ui->birthDateEdit->date().toString("dd.MM.yyyy") +
        "\nТелефон: " + phone +
        "\nСпециалист: " +
        ui->doctorComboBox->currentText() +
        "\nДата приёма: " +
        ui->appointmentDateEdit->date().toString("dd.MM.yyyy") +
        "\nВремя приёма: " +
        ui->appointmentTimeEdit->time().toString("HH:mm");

    QMessageBox message(this);
    message.setWindowTitle("Подтверждение записи");
    message.setIcon(QMessageBox::Information);
    message.setTextFormat(Qt::PlainText);
    message.setText(result);
    message.exec();

    clearForm();
}

void MainWindow::clearForm()
{
    ui->nameEdit->clear();
    ui->phoneEdit->clear();
    ui->birthDateEdit->setDate(QDate(2000, 1, 1));
    ui->doctorComboBox->setCurrentIndex(0);

    ui->appointmentDateEdit->setDate(
        QDate::currentDate().addDays(1)
        );

    ui->appointmentTimeEdit->setTime(QTime(9, 0));
    ui->nameEdit->setFocus();
}
