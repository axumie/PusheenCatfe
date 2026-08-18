#ifndef ADMINCARD_H
#define ADMINCARD_H

#include <QWidget>
#include "product.h"

class QLabel;
class QPushButton;

class AdminCard : public QWidget
{
    Q_OBJECT

public:
    explicit AdminCard(Product* product, QWidget *parent = nullptr);
signals:
    void priceChanged(Product* product, double newPrice);
    void availabilityChanged(Product* product, bool available);
private:
    Product* product;

    QLabel *imageLabel;
    QLabel *nameLabel;
    QLabel *priceLabel;

    QPushButton *editPriceBtn;
    QPushButton *isAvailableBtn;

    bool currentAvailability;
};

#endif
