#ifndef RESULTPAGE_H
#define RESULTPAGE_H

#include <QWidget>
#include <QVBoxLayout>
#include <map>
#include "cartitem.h"

class ResultPage : public QWidget
{
    Q_OBJECT

public:
    explicit ResultPage(QWidget *parent = nullptr);

    void showOrder(const std::map<int, CartItem*>& cartItem);
    void clearLayout(QLayout *layout);
signals:
    void backToMenuClicked();
private:
    QVBoxLayout *layout;
};

#endif // RESULTPAGE_H
