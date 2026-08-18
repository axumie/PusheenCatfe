#include "admincard.h"
#include "pricedialog.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

AdminCard::AdminCard(Product* product, QWidget *parent)
    : QWidget(parent), product(product)
{
    QWidget *card = new QWidget();
    QHBoxLayout *cardLayout = new QHBoxLayout(card);

    currentAvailability = product->isAvailable();

    imageLabel = new QLabel;
    QPixmap pix(product->getImage());
    imageLabel->setPixmap(pix.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    nameLabel = new QLabel(product->getName());
    nameLabel->setStyleSheet("color:#3b1f0b;");
    nameLabel->setMinimumWidth(60);

    priceLabel = new QLabel(QString::number(product->getPrice(), 'f', 0) + " грн");
    priceLabel->setText(QString::number(product->getPrice(), 'f', 0) + " грн");
    priceLabel->setStyleSheet("color:#3b1f0b;");
    priceLabel->setMinimumWidth(60);
    priceLabel->setAlignment(Qt::AlignCenter);

    editPriceBtn = new QPushButton("Змінити ціну");
    editPriceBtn->setStyleSheet("background:#f78bb3; border-radius:10px; padding:6px;");

    isAvailableBtn = new QPushButton(
        product->isAvailable() ? "Немає в наявності" : "Повернути в наявність"
    );
    isAvailableBtn->setStyleSheet("background:#f78bb3; border-radius:10px; padding:6px;");


    connect(editPriceBtn, &QPushButton::clicked, this, [=]()
    {

        PriceDialog dialog(product->getPrice(), this);

        if (dialog.exec() == QDialog::Accepted)
        {
            double newPrice = dialog.getPrice();
            emit priceChanged(product, newPrice);
            product->setPrice(newPrice);
            priceLabel->setText(QString::number(newPrice, 'f', 0) + " грн");
        }
    });

    connect(isAvailableBtn, &QPushButton::clicked, this, [=]() {

        currentAvailability = !currentAvailability;
        emit availabilityChanged(product, currentAvailability);
        isAvailableBtn->setText(
                currentAvailability ? "Немає в наявності"
                : "Повернути в наявність"
            );
    });

    cardLayout->addWidget(imageLabel);
    cardLayout->addWidget(nameLabel);
    cardLayout->addStretch();
    cardLayout->addWidget(priceLabel);
    cardLayout->addWidget(editPriceBtn);
    cardLayout->addWidget(isAvailableBtn);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(card);
}
