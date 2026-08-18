#ifndef CARTITEM_H
#define CARTITEM_H

#include <QWidget>
#include "product.h"

class QLabel;
class QPushButton;

class CartItem : public QWidget
{
    Q_OBJECT

public:
    explicit CartItem(Product* product, QWidget *parent = nullptr);

    int getQuantity() const;
    void increaseQuantity();
    Product* getProduct() const;

signals:
    void quantityChanged(Product* product, int quantity);
    void removed(Product* product);

private:
    Product* product;
    int quantity;

    QLabel *imageLabel;
    QLabel *nameLabel;
    QLabel *quantityLabel;
    QLabel *priceLabel;

    QPushButton *plusButton;
    QPushButton *minusButton;

    void updateUI();
};

#endif
