#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QStringList>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSolveClicked();
    void onClearClicked();
    void onExitClicked();

private:
    void updateStatus(const QString& message, bool isError = false);
    QString processText(const QString& input, int& insertCount);

    QTextEdit *textEditInput;
    QListWidget *listOriginal;
    QListWidget *listResult;
    QLabel *labelCount;
    QLabel *labelStatus;
    QPushButton *btnSolve, *btnClear, *btnExit;
};

#endif
