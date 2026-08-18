#ifndef PRODUCTCARD_H
#define PRODUCTCARD_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include "product.h"

class ProductCard : public QWidget
{
    Q_OBJECT

public:
    explicit ProductCard(Product* product, QWidget *parent = nullptr);
    void reset();
    void refresh();
signals:
    void addToCart(Product*);
private:
    Product* product;

    QLabel *imageLabel;
    QLabel *nameLabel;
    QLabel *descLabel;
    QLabel *priceLabel;
    QLabel *quantityLabel;

    QPushButton *wantButton;
    QPushButton *plusButton;
    QPushButton *minusButton;
};

#endif