#include "pricedialog.h"
#include <QDoubleValidator>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

PriceDialog::PriceDialog(double currentPrice, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Pusheen Catfe");
    setFixedSize(250, 120);

    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *label = new QLabel("Нова ціна:");
    priceEdit = new QLineEdit();
    QDoubleValidator *validator = new QDoubleValidator(0, 10000, 2, this);
    priceEdit->setValidator(validator);
    priceEdit->setText(QString::number(currentPrice));

    QPushButton *okBtn = new QPushButton("Мяв!");
    okBtn->setIcon(QIcon(":/images/pus3.png"));

    setStyleSheet(R"(
    QDialog {
        background-color: #f8c8dc;
        border-radius: 10px;
    }

    QLabel {
        font-size: 14px;
        color: #3b1f0b;
        background-color: #f8c8dc;
    }

    QLineEdit {
        padding: 5px;
        border: 1px solid #f3a6c1;
        border-radius: 5px;
        background:white;
    }

    QPushButton {
        background-color: #f78bb3;
        border-radius: 5px;
        padding: 5px;
    }

    QPushButton:hover {
        background-color: #ff6f91;
    }
    )");

    layout->addWidget(label);
    layout->addWidget(priceEdit);
    layout->addWidget(okBtn);

    connect (okBtn, &QPushButton::clicked, this, &QDialog::accept);
}

double PriceDialog::getPrice() const
{
    bool ok;
    double value = priceEdit->text().toDouble(&ok);
    if(!ok || value < 0)
        return -1;
    return value;
}