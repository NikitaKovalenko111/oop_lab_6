
#ifndef OOP_LAB_4_MAINWINDOW_H
#define OOP_LAB_4_MAINWINDOW_H

#include <QMainWindow>

#include "classes/CommandManager/CommandManager.h"
#include "classes/Storage/Storage.h"


QT_BEGIN_NAMESPACE

namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    Storage* getStorage();

    ~MainWindow() override;

signals:
    void shapeButtonClicked(std::string shape);
    void shapeColorChanged(QColor color);

private:
    Ui::MainWindow *ui;
    Storage* storage;
    QColor selectedColor = QColor("red");

    CommandManager* commandManager;

    void onCircleButtonClicked();
    void onSquareButtonClicked();
    void onTriangleButtonClicked();
    void onRectangleButtonClicked();
    void onEllipseButtonClicked();
    void onLineButtonClicked();

    void showInputs(Shape* shape);
    void deleteInputs();
    void shapeSizeReset();
    void save();
    void load();

    void colorPickerClicked();

protected:
    void keyPressEvent(QKeyEvent *event) override;
};


#endif //OOP_LAB_4_MAINWINDOW_H
