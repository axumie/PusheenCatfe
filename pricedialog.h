#pragma once
#ifndef PRICEDIALOG_H
#define PRICEDIALOG_H

#include <QDialog>

class QLineEdit;

class PriceDialog : public QDialog
{
    Q_OBJECT;
public:
    explicit PriceDialog(double currentPrice, QWidget *parent = nullptr);
    double getPrice() const;
private:
    QLineEdit *priceEdit;
};

#endif // PRICEDIALOG_H
