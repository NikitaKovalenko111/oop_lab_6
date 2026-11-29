
#include "mainwindow.h"

#include <fstream>

#include "ui_mainwindow.h"
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QColorDialog>
#include <QMenuBar>
#include <QFileDialog>

#include "classes/CommandManager/CommandManager.h"
#include "components/PainterWidget/PainterWidget.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    Storage* storage = new Storage();
    CommandManager* cmdManager = new CommandManager();

    this->commandManager = cmdManager;
    this->storage = storage;

    QWidget *central = new QWidget(this);
    ui->setupUi(central);

    ui->widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->widget->setMinimumSize(400, 300);

    resize(900, 600);

    setCentralWidget(central);

    cmdManager->setUpdateFunction([this]() {
        ui->widget->updateMinSize();
        ui->widget->update();
    });

    QMenuBar *bar = new QMenuBar(this);
    setMenuBar(bar);

    QMenu *fileMenu = bar->addMenu("Файл");
    QAction *loadAction = fileMenu->addAction("Открыть");
    QAction *saveAction = fileMenu->addAction("Сохранить");
    connect(saveAction, &QAction::triggered, this, &MainWindow::save);
    connect(loadAction, &QAction::triggered, this, &MainWindow::load);
    connect(ui->widget, &PainterWidget::shapeSizeReseted, this, &MainWindow::shapeSizeReset);
    connect(this, &MainWindow::shapeButtonClicked, ui->widget, &PainterWidget::changeShape);
    connect(this, &MainWindow::shapeColorChanged, ui->widget, &PainterWidget::changeColor);
    connect(ui->widget, &PainterWidget::manySelected, this, [this]() {
            this->showInputs(nullptr);
        });
    connect(ui->widget, &PainterWidget::oneSelected, this, [this]() {
            this->showInputs(ui->widget->getSelectedShape());
        });
    connect(ui->widget, &PainterWidget::noOneSelected, this, [this]() {
        this->showInputs(ui->widget->getSelectedShapeToCreate());
    });

    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onCircleButtonClicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::onLineButtonClicked);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &MainWindow::onSquareButtonClicked);
    connect(ui->pushButton_4, &QPushButton::clicked, this, &MainWindow::onTriangleButtonClicked);
    connect(ui->pushButton_5, &QPushButton::clicked, this, &MainWindow::onRectangleButtonClicked);
    connect(ui->pushButton_6, &QPushButton::clicked, this, &MainWindow::onEllipseButtonClicked);

    ui->widget->setStorage(storage);
    ui->widget->setManager(cmdManager);
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Z && event->modifiers() == Qt::ControlModifier) {
        this->commandManager->undoCommand();
    }
}

void MainWindow::load() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Открыть файл"),
        QDir::homePath(),
        tr("Текстовые файлы (*.txt);;Все файлы (*.*)")
    );

    if (!fileName.isEmpty()) {
        std::ifstream file(fileName.toStdString());

        if (file.is_open()) {
            this->ui->widget->load(file);
        }

        file.close();
    }
}

void MainWindow::save() {
    QString savePath = QFileDialog::getSaveFileName(
        this,
        tr("Сохранить файл как"),
        QDir::homePath() + "/save.txt",
        tr("Текстовые файлы (*.txt);;All Files (*)")
    );

    if (!savePath.isEmpty()) {
        std::ofstream file;

        file.open(savePath.toStdString());

        if (file.is_open()) {
            this->ui->widget->save(file);
        }
    }
}

Storage *MainWindow::getStorage() {
    return this->storage;
}

MainWindow::~MainWindow() {
    delete commandManager;
    delete ui;
    delete this->storage;
}

void MainWindow::deleteInputs() {
    QLayoutItem* item;

    while ((item = ui->verticalLayout_3->takeAt(0)) != nullptr) {

        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }

        delete item;
    }
}

void MainWindow::colorPickerClicked() {
    QColor color = QColorDialog::getColor(Qt::white, this, "Выберите цвет");

    if (!color.isValid()) {
        return;
    }

    this->selectedColor = color;

    emit(shapeColorChanged(color));

    if (ui->widget->getSelectedShapesCount() > 1) {
        this->showInputs(nullptr);
    }
    else if (ui->widget->getSelectedShape()) {
        this->showInputs(ui->widget->getSelectedShape());
    } else {
        this->showInputs(ui->widget->getSelectedShapeToCreate());
    }
}

void MainWindow::shapeSizeReset() {
    if (ui->widget->getSelectedShape()) {
        deleteInputs();
        showInputs(ui->widget->getSelectedShape());
    }
}

void MainWindow::showInputs(Shape* shape) {
    deleteInputs();

    QPushButton* button = new QPushButton();
    button->setStyleSheet("background-color: white");

    connect(button, &QPushButton::clicked, this, &MainWindow::colorPickerClicked);

    this->ui->verticalLayout_3->addWidget(button);

    if (shape == nullptr) {
        QPushButton* groupButton = new QPushButton("Сгруппировать");
        this->ui->verticalLayout_3->addWidget(groupButton);

        QPushButton* ungroupButton = new QPushButton("Разгруппировать");
        this->ui->verticalLayout_3->addWidget(ungroupButton);

        connect(ungroupButton, &QPushButton::clicked, ui->widget, &PainterWidget::ungroup);
        connect(groupButton, &QPushButton::clicked, ui->widget, &PainterWidget::makeGroup);

        return;
    }

    if (shape->getShapeName() == "Group") {
        QPushButton* ungroupButton = new QPushButton("Разгруппировать");
        this->ui->verticalLayout_3->addWidget(ungroupButton);

        connect(ungroupButton, &QPushButton::clicked, ui->widget, &PainterWidget::ungroup);

        return;
    }

    PrimitiveShape* prShape = dynamic_cast<PrimitiveShape*>(shape);

    button->setStyleSheet("background-color: " + prShape->getColors()[0].name());

    std::vector<SizeObject> sizes = prShape->getSizes();

    QSize wsize = this->ui->widget->size();

    for (int i = 0; i < sizes.size(); i++) {
        QLabel* label = new QLabel();
        label->setText(QString::fromStdString(sizes[i].getName()));

        QSpinBox* spinBox = new QSpinBox();
        spinBox->setMinimum(1);
        spinBox->setMaximum(wsize.width());
        spinBox->setValue(prShape->getSizes()[i].getSize());

        connect(spinBox, &QSpinBox::editingFinished, ui->widget, [spinBox, label, this]() {
            ui->widget->changeShapeSize(spinBox->value(), label->text().toStdString());
        });

        ui->verticalLayout_3->addWidget(label);
        ui->verticalLayout_3->addWidget(spinBox);
    }
}

void MainWindow::onCircleButtonClicked() {
    emit this->shapeButtonClicked("Circle");
}

void MainWindow::onEllipseButtonClicked() {
    emit this->shapeButtonClicked("Ellipse");
}

void MainWindow::onRectangleButtonClicked() {
    emit this->shapeButtonClicked("Rectangle");
}

void MainWindow::onSquareButtonClicked() {
    emit this->shapeButtonClicked("Square");
}

void MainWindow::onTriangleButtonClicked() {
    emit this->shapeButtonClicked("Triangle");
}

void MainWindow::onLineButtonClicked() {
    emit this->shapeButtonClicked("Line");
}

