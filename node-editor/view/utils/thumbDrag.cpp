#include "thumbDrag.h"

#include <qpushbutton.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qpainterpath.h>

ThumbDrag::ThumbDrag(QWidget *parent)
	: QWidget(parent)
{
	initUi();
}

void ThumbDrag::initUi()
{
	setWindowFlags(Qt::FramelessWindowHint);
	setAttribute(Qt::WA_TranslucentBackground);
	setFixedSize(140, 34);

	m_imageButton = new QPushButton(this);
	m_imageButton->setFixedSize(20, 20);
	m_imageButton->setIconSize(QSize(20, 20));
	m_imageButton->setFlat(true);
	m_imageButton->setStyleSheet("QPushButton{border:0px solid rgb(0, 0, 0);}");
	m_imageButton->setFocusPolicy(Qt::NoFocus);
	m_imageButton->move(RADIUS - RECT, RADIUS - RECT);

	m_textLabel = new QLabel(this);
	m_textLabel->setFixedSize(TEXT_LENGTH, 20);
	m_textLabel->setAlignment(Qt::AlignVCenter);
	m_textLabel->setFont(QFont("Microsoft YaHei", 8, QFont::Normal));
	m_textLabel->setStyleSheet("QLabel{color:rgba(255, 255, 255, 255); border:0px solid rgb(0, 0, 0);}");
	m_textLabel->setFocusPolicy(Qt::NoFocus);

	QHBoxLayout* layout = new QHBoxLayout(this);
	layout->setSpacing(0);
	layout->addWidget(m_textLabel);
	layout->setContentsMargins(2 * RADIUS, 0, 0, 2);
}

void ThumbDrag::setupIcon(QIcon icon)
{
	m_imageButton->setIcon(QIcon(icon));
}

void ThumbDrag::setupText(QString text)
{
	m_textLabel->setText(text);
	int textSize = fontMetrics().horizontalAdvance(text);  //字符超长检测
	if (textSize > TEXT_LENGTH) {
		QString Elide_text = fontMetrics().elidedText(text, Qt::ElideRight, TEXT_LENGTH);
		m_textLabel->setText(Elide_text);
	}
}

void ThumbDrag::setIconSize(int size)
{
	m_imageButton->setIconSize(QSize(size, size));
}

void ThumbDrag::paintEvent(QPaintEvent*)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);
	painter.setPen(Qt::NoPen);
	painter.setBrush(QColor(114, 164, 250, 200));

	QPainterPath painterPath;
	painterPath.addRoundedRect(QRect(0, 0, width(), height()), RADIUS, RADIUS);  //Rect
	painterPath.addEllipse(RADIUS - ELLIPSE_RADIUS, RADIUS - ELLIPSE_RADIUS, ELLIPSE_RADIUS * 2, ELLIPSE_RADIUS * 2);
	painter.drawPath(painterPath);

	painter.setBrush(QColor(255, 255, 255, 200));
	painter.drawEllipse(RADIUS - ELLIPSE_RADIUS, RADIUS - ELLIPSE_RADIUS, ELLIPSE_RADIUS * 2, ELLIPSE_RADIUS * 2);
}