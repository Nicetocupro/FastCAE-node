#pragma once

#include <QWidget>

#define RADIUS 17             //窗口边角的弧度
#define ELLIPSE_RADIUS 12     //内部小圆半径
#define RECT 10               //图标长/宽的一半
#define TEXT_LENGTH 100

class QPushButton;
class QLabel;

class ThumbDrag  : public QWidget
{
	Q_OBJECT

public:
	ThumbDrag(QWidget *parent = nullptr);

	void setupIcon(QIcon icon);
	void setupText(QString str);
	void setIconSize(int size);

private:
	QPushButton* m_imageButton = nullptr;
	QLabel* m_textLabel = nullptr;

private:
	void initUi();
	void paintEvent(QPaintEvent*);
};

