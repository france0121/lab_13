#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QListWidget>
#include <QPushButton>
#include <QGroupBox>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("ЛР 13 — Вариант 29");
    resize(900, 650);

    // ========== ГРУППА ВВОДА ==========
    textEditInput = new QTextEdit;
    textEditInput->setPlaceholderText(
        "Введите текст на русском или английском языке.\n"
        "Слова должны разделяться пробелами.\n\n"
        "Пример: кот собака дом машина трактор"
    );

    QGroupBox *inputGroup = new QGroupBox("Входной текст");
    QVBoxLayout *inputLayout = new QVBoxLayout;
    inputLayout->addWidget(new QLabel("Введите текст (слова через пробелы):"));
    inputLayout->addWidget(textEditInput);
    inputGroup->setLayout(inputLayout);

    // ========== ГРУППА ВЫВОДА ==========
    QGroupBox *outputGroup = new QGroupBox("Результаты");

    QHBoxLayout *outputLayout = new QHBoxLayout;

    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addWidget(new QLabel("Исходный текст (по словам):"));
    listOriginal = new QListWidget;
    leftLayout->addWidget(listOriginal);

    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->addWidget(new QLabel("Результат (после вставки 'К'):"));
    listResult = new QListWidget;
    rightLayout->addWidget(listResult);

    outputLayout->addLayout(leftLayout);
    outputLayout->addLayout(rightLayout);
    outputGroup->setLayout(outputLayout);

    // ========== СЧЁТЧИК ВСТАВОК ==========
    labelCount = new QLabel("Количество вставок: 0");
    labelCount->setAlignment(Qt::AlignCenter);
    labelCount->setStyleSheet("QLabel { font-size: 14px; font-weight: bold; color: #2c3e50; padding: 10px; background-color: #ecf0f1; border-radius: 5px; }");

    // ========== КНОПКИ ==========
    btnSolve = new QPushButton("Обработать");
    btnClear = new QPushButton("Очистить");
    btnExit = new QPushButton("Выход");

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(btnSolve);
    btnLayout->addWidget(btnClear);
    btnLayout->addWidget(btnExit);
    btnLayout->addStretch();

    // ========== СТАТУСНАЯ СТРОКА ==========
    labelStatus = new QLabel("Введите текст и нажмите 'Обработать'");
    labelStatus->setAlignment(Qt::AlignCenter);
    labelStatus->setMinimumHeight(40);
    labelStatus->setStyleSheet("QLabel { padding: 10px; border-radius: 5px; background-color: #ecf0f1; color: #34495e; }");

    // ========== ОСНОВНОЙ МАКЕТ ==========
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(inputGroup);
    mainLayout->addWidget(outputGroup);
    mainLayout->addWidget(labelCount);
    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(labelStatus);

    QWidget *central = new QWidget;
    central->setLayout(mainLayout);
    setCentralWidget(central);

    // ========== ПОДКЛЮЧЕНИЕ СИГНАЛОВ ==========
    connect(btnSolve, &QPushButton::clicked, this, &MainWindow::onSolveClicked);
    connect(btnClear, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(btnExit, &QPushButton::clicked, this, &MainWindow::onExitClicked);
}

MainWindow::~MainWindow() {}

// Функция обработки текста: вставка буквы 'К' в середину слов чётной длины
QString MainWindow::processText(const QString& input, int& insertCount) {
    insertCount = 0;
    QStringList words = input.split(' ', Qt::SkipEmptyParts);
    QStringList resultWords;

    for (const QString& word : words) {
        int len = word.length();
        if (len % 2 == 0 && len > 0) {
            // Слово чётной длины — вставляем 'К' в середину
            int mid = len / 2;
            QString newWord = word.left(mid) + "К" + word.mid(mid);
            resultWords.append(newWord);
            insertCount++;
        } else {
            // Слово нечётной длины или пустое — оставляем как есть
            resultWords.append(word);
        }
    }

    return resultWords.join(" ");
}

// Обновление статусной строки
void MainWindow::updateStatus(const QString& message, bool isError) {
    labelStatus->setText(message);
    if (isError) {
        labelStatus->setStyleSheet("QLabel { background-color: #f8d7da; color: #721c24; padding: 10px; border-radius: 5px; }");
    } else {
        labelStatus->setStyleSheet("QLabel { background-color: #d4edda; color: #155724; padding: 10px; border-radius: 5px; }");
    }
}

// Обработчик кнопки "Обработать"
void MainWindow::onSolveClicked() {
    listOriginal->clear();
    listResult->clear();

    QString inputText = textEditInput->toPlainText().trimmed();

    if (inputText.isEmpty()) {
        updateStatus("Ошибка: введите текст!", true);
        QMessageBox::warning(this, "Ошибка", "Введите текст для обработки!");
        return;
    }

    // Разбиваем исходный текст на слова для отображения
    QStringList originalWords = inputText.split(' ', Qt::SkipEmptyParts);
    for (const QString& word : originalWords) {
        listOriginal->addItem(word);
    }

    // Обработка текста
    int insertCount = 0;
    QString resultText = processText(inputText, insertCount);

    // Разбиваем результат на слова для отображения
    QStringList resultWords = resultText.split(' ', Qt::SkipEmptyParts);
    for (const QString& word : resultWords) {
        listResult->addItem(word);
    }

    // Обновляем счётчик вставок
    labelCount->setText(QString("Количество вставок: %1").arg(insertCount));

    updateStatus(QString("Обработка завершена. Вставок: %1").arg(insertCount));
}

// Обработчик кнопки "Очистить"
void MainWindow::onClearClicked() {
    textEditInput->clear();
    listOriginal->clear();
    listResult->clear();
    labelCount->setText("Количество вставок: 0");
    updateStatus("Поля очищены. Введите новый текст.");
    textEditInput->setFocus();
}

// Обработчик кнопки "Выход"
void MainWindow::onExitClicked() {
    close();
}
