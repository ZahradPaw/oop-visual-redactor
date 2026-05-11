#pragma once

#include "stdafx.h"
#include "PaintBox.h"
#include "ObjectTreeView.h"
#include "./ui_mainwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void set_circle_tool(); 
    void set_square_tool();
    void set_triangle_tool();
    void set_shapes_color();
    void set_shapes_group();
    void set_shapes_ungroup();
    void clear_paint_box(); 
    void save();
    void load();
    void undo();
    void redo(); 
    void set_arrow(); 

private:
    Ui::MainWindow* ui;
    PaintBox* paint_box;
    ObjectTreeView* tree_view; 

};
