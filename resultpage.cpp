#include "resultpage.h"
#include <QLabel>
#include <QGridLayout>
#include <QPushButton>
#include <QPixmap>

ResultPage::ResultPage(QWidget *parent)
    : QWidget(parent)
{
    layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
}

void ResultPage::showOrder(const std::map<int, CartItem*>& cartItems)
{
    clearLayout(layout);

    QLabel *text = new QLabel("Смачного! =^^=");
    text->setAlignment(Qt::AlignCenter);
    text->setStyleSheet("font-size:26px; font-weight:600; color:#3b1f0b;");
    QLabel *subtext = new QLabel("Ocь ваше замовлення! Приходьте ще!");
    subtext->setAlignment(Qt::AlignCenter);
    subtext->setStyleSheet("font-size:18px; font-weight:400; color:#3b1f0b;");

    QGridLayout *grid = new QGridLayout();
    grid->setAlignment(Qt::AlignCenter);
    grid->setSpacing(10);

    int colCount = 7;
    int i = 0;

    for(auto &pair : cartItems)
    {
        CartItem* cartItem = pair.second;
        Product* product = cartItem->getProduct();
        int quantity = cartItem->getQuantity();

        QWidget *itemWidget = new QWidget();
        itemWidget->setStyleSheet(
            "background:white;"
            "border-radius:10px;"
            "padding:5px;"
            );
        QVBoxLayout *itemLayout = new QVBoxLayout(itemWidget);
        itemLayout->setAlignment(Qt::AlignCenter);
        itemLayout->setSpacing(2);

        QLabel *img = new QLabel();
        QPixmap pix(product->getImage());

        img->setPixmap(pix.scaled(80, 80, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        img->setAlignment(Qt::AlignCenter);
        img->setStyleSheet("padding: 4px;");

        itemLayout->addWidget(img);
        if(quantity > 1)
        {
            QLabel *qty = new QLabel("x" + QString::number(quantity));
            qty->setAlignment(Qt::AlignCenter);
            qty->setStyleSheet("font-size:14px; color:#6b4c3b;");

            itemLayout->addWidget(qty);
        }

        int row = i / colCount;
        int col = i % colCount;

        grid->addWidget(itemWidget, row, col);
        i++;
    }

    QWidget *gridWidget = new QWidget();
    gridWidget->setLayout(grid);
    gridWidget->setMaximumWidth(800);
    //gridWidget->setStyleSheet("background:#f8c8dc; border-radius:10px; padding:3px");


    QPushButton *backButton = new QPushButton("Ням!");
    backButton->setIcon(QIcon(":/images/pus3.png"));
    backButton->setStyleSheet("background:#f78bb3; color:#3b1f0b; border-radius:10px; padding: 6px;");
    backButton->setFixedWidth(100);


    connect(backButton, &QPushButton::clicked, this, &ResultPage::backToMenuClicked);


    layout->addWidget(text);
    layout->addWidget(subtext);
    layout->addStretch();
    layout->addWidget(gridWidget, 0, Qt::AlignCenter);
    layout->addStretch();
    layout->addWidget(backButton, 0, Qt::AlignCenter);
}

void ResultPage::clearLayout(QLayout *layout)
{
    if(!layout) return;

    QLayoutItem *item;
    while((item = layout->takeAt(0)) != nullptr)
    {
        if(item->widget())
        {
            delete item->widget();
        }
        else if(item->layout())
        {
            clearLayout(item->layout());
        }
        delete item;
    }
}