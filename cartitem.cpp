#include "cartitem.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>

CartItem::CartItem(Product* product, QWidget *parent)
    : QWidget(parent), product(product), quantity(1)
{
    QHBoxLayout *layout = new QHBoxLayout(this);

    imageLabel = new QLabel();
    QPixmap pix(product->getImage());
    imageLabel->setPixmap(pix.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    nameLabel = new QLabel(product->getName());
    nameLabel->setStyleSheet("color:#3b1f0b;");
    nameLabel->setMinimumWidth(60);

    minusButton = new QPushButton("-");
    minusButton->setFixedSize(30,30);
    minusButton->setStyleSheet("background:#f78bb3; color:#3b1f0b; border-radius:10px; padding:6px;");
    plusButton = new QPushButton("+");
    plusButton->setFixedSize(30, 30);
    plusButton->setStyleSheet("background:#f78bb3; color:#3b1f0b; border-radius:10px; padding:6px;");
    quantityLabel = new QLabel("1");
    quantityLabel->setFixedSize(30, 30);
    quantityLabel->setStyleSheet("background:#f78bb3; color:#3b1f0b; border-radius:10px; padding:6px;");


    priceLabel = new QLabel();
    priceLabel->setText(QString::number(product->getPrice(), 'f', 0) + " грн");
    priceLabel->setStyleSheet("color:#3b1f0b;");
    priceLabel->setMinimumWidth(60);
    priceLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(imageLabel);
    layout->addWidget(nameLabel);
    layout->addStretch();
    layout->addWidget(priceLabel);
    layout->addWidget(minusButton);
    layout->addWidget(quantityLabel);
    layout->addWidget(plusButton);


    connect(plusButton, &QPushButton::clicked, this, [=]() {
     quantity++;
     updateUI();
     emit quantityChanged(product, quantity);
    });

    connect(minusButton, &QPushButton::clicked, this, [=]() {
     quantity--;

        if(quantity <= 0)
        {
         emit removed(product);
         this->deleteLater();
         return;
        }
     updateUI();
     emit quantityChanged(product, quantity);
    });

    updateUI();
}


void CartItem::updateUI()
{
    quantityLabel->setText(QString::number(quantity));

    double total = quantity * product->getPrice();
    priceLabel->setText(QString::number(total) + " грн");
}

int CartItem::getQuantity() const
{
    return quantity;
}

void CartItem::increaseQuantity()
{
    quantity++;
    updateUI();
}

Product* CartItem::getProduct() const
{
    return product;
}
