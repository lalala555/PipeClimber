#ifndef CUSTOMTIPBOX_H
#define CUSTOMTIPBOX_H
#include <QWidget>
#include <QLabel>
#include <QPropertyAnimation>
#include <QTimer>
#include <QGraphicsOpacityEffect>
#include <QHBoxLayout>

class CustomTipBox : public QWidget {
public:
    CustomTipBox(QWidget* parent = nullptr) : QWidget(parent) {
        // 设置无边框和透明背景
        setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
        setAttribute(Qt::WA_TranslucentBackground);

        // 设置样式
        QLabel* label = new QLabel(this);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("QLabel {"
                             "color: white;"
                             "background-color: rgb(11,21,29);"
                             "border: 1px solid rgb(1,129,142);"
                             "border-radius: 10px;"
                             "padding: 10px 20px;"
                             "}");

        // 设置布局
        QHBoxLayout* layout = new QHBoxLayout(this);
        layout->addWidget(label);
        setLayout(layout);

        // 设置动画
        animation = new QPropertyAnimation(this, "windowOpacity");
        animation->setDuration(1000); // 淡出动画持续1秒
        animation->setStartValue(1);
        animation->setEndValue(0);
       // animation->setEasingCurve(QEasingCurve::OutQuad);

       // connect(animation, &QPropertyAnimation::finished, this, &CustomTipBox::hide);
        connect(animation, &QPropertyAnimation::finished, this,[&]()
        {
            this->hide();
            this->setWindowOpacity(1.0);
        });
    }

    void setText(const QString& text) {
        findChild<QLabel*>()->setText(text);
        adjustSize(); // 根据文本调整大小
    }

    void showCustomTipBox(int timeout = 500) {
        animation->stop();
        this->setWindowOpacity(1.0);
        show();
        raise();
        QTimer::singleShot(timeout, this, [this]() {
            animation->start();
        });
    }

    // 居中显示在父控件中
    void showInCenter(QWidget* parent,int timeout = 2000) {
        if (parent) {
            QPoint center = parent->rect().center();
            move(parent->mapToGlobal(center) - QPoint(width()/2, height()/2));
        }
        showCustomTipBox(timeout);
    }

private:
    QPropertyAnimation* animation;
    //QGraphicsOpacityEffect* effect;
};
#endif // CUSTOMTIPBOX_H
