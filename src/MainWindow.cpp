#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent) 
	: QMainWindow(parent), ui(new Ui::MainWindow) {
	ui->setupUi(this);
	setMinimumSize(500, 500); 

	QHBoxLayout* layout = new QHBoxLayout(this);
	ui->centralwidget->setLayout(layout);

	// Область рисования
	paint_box = new PaintBox(this);
	paint_box->setFocusPolicy(Qt::StrongFocus);

	// Tree View с объектами контейнера
	tree_view = new ObjectTreeView(paint_box->getStorage(), this);
	tree_view->setHeaderHidden(true);
	tree_view->setMaximumWidth(200);

	// Связка Tree View с обновлением поля для рисования
	connect(tree_view, &ObjectTreeView::objectSelected, 
		[this](PaintObject*) { paint_box->update(); });

	layout->addWidget(tree_view);
	layout->addWidget(paint_box);

	// Панель инструментов
	QActionGroup* shapeActionGroup = new QActionGroup(this);
	shapeActionGroup->setExclusive(true);

	// Фигуры
	ui->actioncircle->setCheckable(true);
	ui->actioncircle->setChecked(true);
	shapeActionGroup->addAction(ui->actioncircle); 
	connect(ui->actioncircle, &QAction::triggered, this, &MainWindow::set_circle_tool);

	ui->actionsquare->setCheckable(true);
	shapeActionGroup->addAction(ui->actionsquare);
	connect(ui->actionsquare, &QAction::triggered, this, &MainWindow::set_square_tool);

	ui->actiontriangle->setCheckable(true);
	shapeActionGroup->addAction(ui->actiontriangle);
	connect(ui->actiontriangle, &QAction::triggered, this, &MainWindow::set_triangle_tool);

	// Установка цвета
	connect(ui->actioncolor, &QAction::triggered, this, &MainWindow::set_shapes_color);

	// Группировка
	connect(ui->actiongroup, &QAction::triggered, this, &MainWindow::set_shapes_group);

	// Разгруппировка
	connect(ui->actionungroup, &QAction::triggered, this, &MainWindow::set_shapes_ungroup);

	// Очистка поля рисования
	connect(ui->actionclear, &QAction::triggered, this, &MainWindow::clear_paint_box);

	// Сохранение 
	connect(ui->actionsave, &QAction::triggered, this, &MainWindow::save);

	// Загрузка
	connect(ui->actionload, &QAction::triggered, this, &MainWindow::load);

	// Выход
	connect(ui->actionquit, &QAction::triggered, this, &MainWindow::close);

	// Отмена действия
	connect(ui->actionundo, &QAction::triggered, this, &MainWindow::undo);

	// Повтор действия
	connect(ui->actionredo, &QAction::triggered, this, &MainWindow::redo);

	// Создание стрелки
	ui->actionarrow->setCheckable(true);
	connect(ui->actionarrow, &QAction::triggered, this, &MainWindow::set_arrow);
}

void MainWindow::set_circle_tool() {
	paint_box->setCurrentShapeType(PaintBox::ShapeType::CircleShape);
}

void MainWindow::set_square_tool() {
	paint_box->setCurrentShapeType(PaintBox::ShapeType::SquareShape);
}

void MainWindow::set_triangle_tool() {
	paint_box->setCurrentShapeType(PaintBox::ShapeType::TriangleShape);
}

void MainWindow::set_shapes_color() {
	paint_box->changeColorSelected();
}

void MainWindow::set_shapes_group() {
	paint_box->groupSelected();
}

void MainWindow::set_shapes_ungroup() {
	paint_box->ungroupSelected();
}

void MainWindow::clear_paint_box() {
	paint_box->clearCanvas(); 
}

void MainWindow::save() {
	QString filename = QFileDialog::getSaveFileName(this, 
		"Сохранить файл", "", "Text files (*.txt)");

	if (!filename.isEmpty()) {
		paint_box->saveToFile(filename);
	}
}

void MainWindow::load() {
	QString filename = QFileDialog::getOpenFileName(this, 
		"Загрузить файл", "", "Text files (*.txt)");

	if (!filename.isEmpty()) {
		paint_box->loadFromFile(filename);
	}
}

void MainWindow::undo() {
	paint_box->undo();
}

void MainWindow::redo() {
	paint_box->redo();
}

void MainWindow::set_arrow() {
	paint_box->setArrowMode(ui->actionarrow->isChecked());
}
