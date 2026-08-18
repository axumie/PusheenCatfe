#include "productcard.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QDebug>

ProductCard::ProductCard(Product* product, QWidget *parent)
    : QWidget(parent), product(product)
{
    setFixedSize(250, 350);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QWidget *card = new QWidget();
    mainLayout->addWidget(card);
    card->setStyleSheet("background:white; border-radius:15px;");

    QVBoxLayout *cardLayout = new QVBoxLayout(card);

    imageLabel = new QLabel();
    imageLabel->setFixedSize(150, 150);


    QPixmap pix(product->getImage());

    imageLabel->setPixmap(pix.scaled(
        120, 120,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation)
    );

    nameLabel = new QLabel(product->getName());
    descLabel = new QLabel(product->getDescription());

    priceLabel = new QLabel();
    priceLabel->setText(QString::number(product->getPrice(), 'f', 0) + " грн");

    nameLabel->setAlignment(Qt::AlignCenter);

    imageLabel->setAlignment(Qt::AlignCenter);
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setWordWrap(true);
    descLabel->setAlignment(Qt::AlignJustify);
    priceLabel->setAlignment(Qt::AlignCenter);
    nameLabel->setStyleSheet("color:#3b1f0b; font-weight:bold;");
    descLabel->setStyleSheet("color:#3b1f0b;");
    priceLabel->setStyleSheet("color:#3b1f0b;");
    nameLabel->setFixedHeight(30);
    descLabel->setFixedHeight(70);
    priceLabel->setFixedHeight(20);

    wantButton = new QPushButton("Хочу!");
    wantButton->setIcon(QIcon(":/images/pus3.png"));    // 🐾
    wantButton->setStyleSheet("background:#f78bb3; color:#3b1f0b; border-radius:10px; padding:6px;");

    if(!product->isAvailable())
    {
        wantButton->setText("Поки немає :(");
        wantButton->setEnabled(false);
    }
    else
    {
        wantButton->setText("Хочу!");
        wantButton->setEnabled(true);
    }


    cardLayout->addWidget(imageLabel, 0 , Qt::AlignCenter);
    cardLayout->addWidget(nameLabel);
    cardLayout->addWidget(descLabel);
    cardLayout->addWidget(priceLabel);

    cardLayout->addStretch();

    cardLayout->addWidget(wantButton);

    connect(wantButton, &QPushButton::clicked, this, [=]() {
        wantButton->setText("В кошику!");
        wantButton->setEnabled(false);
        emit addToCart(product);
    });
}

void ProductCard::reset()
{
    wantButton->setText("Хочу!");
    wantButton->setEnabled(true);
}

void ProductCard::refresh()
{
    QPixmap pix(product->getImage());
    imageLabel->setPixmap(pix.scaled(
        120, 120,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation)
                          );

    nameLabel->setText(product->getName());
    descLabel->setText(product->getDescription());

    priceLabel->setText(QString::number(product->getPrice(), 'f', 0) + " грн");

    if(!product->isAvailable())
    {
        wantButton->setText("Поки немає :(");
        wantButton->setEnabled(false);
    }
    else
    {
        wantButton->setText("Хочу!");
        wantButton->setEnabled(true);
    }
}