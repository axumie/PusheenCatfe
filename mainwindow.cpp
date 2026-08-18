#include "mainwindow.h"
#include "product.h"
#include "jsonhelper.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(900, 600);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);


    // NAVBAR
    QWidget *nav = new QWidget();
    nav->setStyleSheet("background:#f78bb3; color:#3b1f0b; font-weight:bold; border-radius:10px;");
    QHBoxLayout *navLayout = new QHBoxLayout(nav);

    QLabel *logo = new QLabel();
    QPixmap pix(":/images/pus9.png");
    logo->setPixmap(pix);
    logo->setFixedSize(50,50);
    logo->setScaledContents(true);

    QLabel *title = new QLabel("Pusheen Cafe :3");
    QPushButton *menubtn = new QPushButton("Меню");
    QPushButton *cartbtn = new QPushButton("Кошик");
    QPushButton *adminbtn = new QPushButton("Адмін");

    menubtn->setStyleSheet("background:transparent;");
    cartbtn->setStyleSheet("background:transparent;");
    adminbtn->setStyleSheet("background:transparent; color:#613b35;");

    navLayout->addWidget(logo);
    navLayout->addWidget(title);
    navLayout->addStretch();
    navLayout->addWidget(menubtn);
    navLayout->addSpacing(15);
    navLayout->addWidget(cartbtn);
    navLayout->addSpacing(15);
    navLayout->addWidget(adminbtn);
    navLayout->addSpacing(1);

    mainLayout->addWidget(nav);

    //STACK
    stack = new QStackedWidget();
    mainLayout->addWidget(stack, 1);

    //MENU PAGE
    menuPage = new QWidget();
    QVBoxLayout *menuLayout = new QVBoxLayout(menuPage);
    menuLayout->setContentsMargins(0, 0, 0, 0);
    menuLayout->setSpacing(0);

    QScrollArea *scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("background:#f8c8dc; border-radius:10px; padding:3px");
    scroll->setContentsMargins(0, 0, 0, 0);

    QWidget *container = new QWidget();
    QVBoxLayout *scrollLayout = new QVBoxLayout(container);

    //BANNER
    QLabel *banner = new QLabel();
    banner->setFixedHeight(200);

    QPixmap bannerPix(":/images/cafetitle.jpg");
    banner->setPixmap(
    bannerPix.scaled(800, 200, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation)
    );
    banner->setAlignment(Qt::AlignCenter);
    banner->setStyleSheet("border-radius:15px;");

    scrollLayout->addWidget(banner);

    //MENU LABEL
    QLabel *menuTitle = new QLabel("Меню <3");
    menuTitle->setAlignment(Qt::AlignCenter);
    menuTitle->setStyleSheet("font-size:24px; font-weight:bold; color:#3b1f0b;");
    scrollLayout->addWidget(menuTitle);

    //GRID
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(10);
    grid->setContentsMargins(10, 10, 10, 10);

    products = loadProducts();

    int index = 0;
    for(auto product : products)
    {
        if(!product->isAvailable()) continue;

        int row = index / 3;
        int col = index % 3;

        ProductCard* card = new ProductCard(product, this);

        productCards[product->getId()] = card;

        connect(card, &ProductCard::addToCart, this, [this](Product* p){
            addToCart(p);
            updateTotalPrice();
            updateCartUI();
        });

        grid->addWidget(card, row, col);
        index++;
    }
    scrollLayout->addLayout(grid);
    scrollLayout->addStretch();

    scroll->setWidget(container);
    menuLayout->addWidget(scroll);

    //CART PAGE
    cartPage = new QWidget();
    QVBoxLayout *cartLayout = new QVBoxLayout(cartPage);
    cartLayout->setContentsMargins(0, 0, 0, 0);
    cartLayout->setSpacing(10);

    QWidget *cartContainer = new QWidget();
    cartContainer->setStyleSheet("background:#f8c8dc; border-radius:10px; color:#3b1f0b;");
    QVBoxLayout *innerLayout = new QVBoxLayout(cartContainer);
    innerLayout->setContentsMargins(10, 10, 10, 10);
    innerLayout->setSpacing(10);

    QLabel *cartTitle = new QLabel("Кошик");
    cartTitle->setAlignment(Qt::AlignCenter);
    cartTitle->setStyleSheet("font-size:24px; font-weight:bold; color:#3b1f0b;");

    emptyLabel = new QLabel("Кошик ще порожній!");
    emptyLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    emptyLabel->setAlignment(Qt::AlignCenter);
    emptyLabel->setStyleSheet("font-size:14px; color:#6b4c3b;");

    totalPriceLabel = new QLabel("Сума: 0 грн");
    totalPriceLabel->setAlignment(Qt::AlignCenter);
    QFont font = totalPriceLabel->font();
    font.setPointSize(10);
    font.setBold(false);
    totalPriceLabel->setFont(font);

    confirmButton = new QPushButton("Мяв!");
    confirmButton->setIcon(QIcon(":/images/pus3.png"));
    confirmButton->setStyleSheet("background:#f78bb3; color:#3b1f0b; border-radius:10px; padding:6px;");
    confirmButton->hide();

    secscroll = new QScrollArea();
    secscroll->setWidgetResizable(true);
    secscroll->setStyleSheet("background:#f8c8dc; border-radius:10px; padding:3px");
    secscroll->setMaximumHeight(400);
    secscroll->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QWidget *itemsArea = new QWidget();
    itemsArea->setStyleSheet("background:white; border-radius:10px;");

    cartItemsLayout = new QVBoxLayout(itemsArea);
    cartItemsLayout->addSpacing(8);
    cartItemsLayout->addStretch();
    secscroll->setWidget(itemsArea);

    innerLayout->addWidget(cartTitle);
    innerLayout->addWidget(emptyLabel);
    innerLayout->addWidget(secscroll);
    innerLayout->addWidget(totalPriceLabel);
    innerLayout->addWidget(confirmButton);

    cartLayout->addWidget(cartContainer);

    //ORDER PAGE
    orderPage = new QWidget();
    QVBoxLayout *orderLayout = new QVBoxLayout(orderPage);
    orderLayout->setAlignment(Qt::AlignCenter);

    QLabel *titleLabel = new QLabel("Готуємо . . .");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size:22px; font-weight:bold; color:#3b1f0b;");

    QLabel *cookingLabel = new QLabel();
    QPixmap pixmap(":/images/cooking.png");
    cookingLabel->setPixmap(
        pixmap.scaled(200, 200, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation)
    );
    cookingLabel->setAlignment(Qt::AlignCenter);

    progressBar = new QProgressBar();
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setFixedWidth(300);
    progressBar->setTextVisible(false);
    progressBar->setStyleSheet(
        "QProgressBar {"
        "border: 2px solid #f78bb3;"
        "border-radius: 10px;"
        "background:white;"
        "}"
        "QProgressBar::chunk {"
        "background-color:#f78bb3;"
        "border-radius: 8px;"
        "}"
        );

    orderLayout->addStretch();
    orderLayout->addWidget(titleLabel);
    orderLayout->addWidget(progressBar);
    orderLayout->addStretch();
    orderLayout->addWidget(cookingLabel);
    orderLayout->addStretch();


    //RESULT PAGE
    resultPage = new ResultPage();


    //ADMIN PAGE
    adminPage = new QWidget();

    QVBoxLayout *adminMainLayout = new QVBoxLayout(adminPage);
    adminMainLayout->setContentsMargins(0, 0, 0, 0);
    adminMainLayout->setSpacing(10);

    QWidget *adminContainer = new QWidget();
    adminContainer->setStyleSheet("background:#f8c8dc; border-radius:10px; color:#3b1f0b;");
    QVBoxLayout *innerAdminLayout = new QVBoxLayout(adminContainer);
    innerAdminLayout->setContentsMargins(10, 10, 10, 10);
    innerAdminLayout->addSpacing(10);

    QLabel *adminTitle = new QLabel("Панель Адміністратора");
    adminTitle->setAlignment(Qt::AlignCenter);
    adminTitle->setStyleSheet("font-size:24px; font-weight:bold;");

    adminScroll = new QScrollArea();
    adminScroll->setWidgetResizable(true);
    adminScroll->setStyleSheet("background:#f8c8dc; border-radius:10px; padding:3px");
    adminScroll->setMaximumHeight(400);
    adminScroll->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QWidget *adminItemsWidget = new QWidget();
    adminItemsWidget->setStyleSheet("background:white; border-radius:10px;");

    adminCardsLayout = new QVBoxLayout(adminItemsWidget);
    adminCardsLayout->addSpacing(2);
    adminScroll->setWidget(adminItemsWidget);

    for(auto product : products)
    {
        AdminCard* card = new AdminCard(product, this);
        adminCardsLayout->addWidget(card);

        connect(card, &AdminCard::priceChanged, this, [this](Product* product, double newPrice)
                {
            pendingPrices[product] = newPrice;
        });

        connect(card, &AdminCard::availabilityChanged, this, [this](Product* product, bool available)
                {
            pendingAvailability[product] = available;
        });
    }

    saveChangesBtn = new QPushButton("Зберегти зміни!");
    saveChangesBtn->setIcon(QIcon(":/images/pus3.png"));
    saveChangesBtn->setStyleSheet("background:#f78bb3; border-radius:10px; padding:8px;");

    innerAdminLayout->addWidget(adminTitle);
    innerAdminLayout->addWidget(adminScroll);
    innerAdminLayout->addWidget(saveChangesBtn);


    adminMainLayout->addWidget(adminContainer);

    //ADD TO STACK
    stack->addWidget(menuPage);
    stack->addWidget(cartPage);
    stack->addWidget(adminPage);
    stack->addWidget(orderPage);
    stack->addWidget(resultPage);
    stack->addWidget(adminPage);

    //SWITCH
    connect(menubtn, &QPushButton::clicked, this, [=]()
            {
        stack->setCurrentIndex(0);
    });

    connect(cartbtn, &QPushButton::clicked, this, [=]()
            {
        stack->setCurrentIndex(1);
    });

    //OTHER CONNECTIONS
    connect(confirmButton, &QPushButton::clicked, this, [=]()
    {
        progressValue = 0;
        progressBar->setValue(0);

        stack->setCurrentWidget(orderPage);

        orderTimer->start(80);
    });

    connect(adminbtn, &QPushButton::clicked, this, [=]()
            {
        stack->setCurrentWidget(adminPage);
    });

    orderTimer = new QTimer(this);

    connect(orderTimer, &QTimer::timeout, this, [=]()
            {
                progressValue += 2;
                progressBar->setValue(progressValue);

                if(progressValue >= 100)
                {
                    orderTimer->stop();
                    onOrderFinished();
                }
            });

    connect(saveChangesBtn, &QPushButton:: clicked, this, [this]()
            {
        for(auto &pair : pendingPrices)
            pair.first->setPrice(pair.second);
        for(auto &pair : pendingAvailability)
            pair.first->setAvailable(pair.second);

        saveProduct(products);

        pendingPrices.clear();
        pendingAvailability.clear();

        for(auto &pair : productCards)
        {
            pair.second->refresh();
        }

        stack->setCurrentWidget(menuPage);
    });

    updateCartUI();
}

void MainWindow::addToCart(Product* product)
{
    int id = product->getId();

    if(cartItems.count(id))
    {
        cartItems[id]->increaseQuantity();
        updateTotalPrice();
        updateCartUI();
        return;
    }

    CartItem *item = new CartItem(product);
    cartItems[id] = item;
    cartItemsLayout->insertWidget(cartItemsLayout->count() - 1, item);

    connect(item, &CartItem::quantityChanged, this, [=](Product*p, int quantity)
            {
        int id = p->getId();

        if(quantity == 0)
            {
            cartItemsLayout->removeWidget(item);
            item->deleteLater();
            cartItems.erase(id);

            updateMenuCard(p);
        }
        updateTotalPrice();
        updateCartUI();
    });

    connect(item, &CartItem::removed, this, [=](Product* p)
    {
      int id = p->getId();
      cartItems.erase(id);

      updateTotalPrice();
      updateCartUI();
      updateMenuCard(p);
    });

    connect(resultPage, &ResultPage::backToMenuClicked, this, [=]()
            {
        clearCart();
        stack->setCurrentIndex(0);
    });

    updateTotalPrice();
    updateCartUI();
}


void MainWindow::updateMenuCard(Product* product)
{
    int id = product->getId();
    if(productCards.count(id))
    {
        productCards[id]->reset();
    }
}

void MainWindow::updateCartUI()
{
    if(cartItems.empty())
    {
        emptyLabel->show();
        secscroll->hide();
        confirmButton->hide();
        totalPriceLabel->hide();
    }
    else
    {
        emptyLabel->hide();
        secscroll->show();
        confirmButton->show();
        totalPriceLabel->show();
    }
}

void MainWindow::updateTotalPrice()
{
    double total = 0;

    for(auto &pair: cartItems)
    {
        CartItem* item = pair.second;
        int quantity = item->getQuantity();
        double price = item->getProduct()->getPrice();

        total += quantity * price;
    }
    totalPriceLabel->setText("Сума: " + QString::number(total, 'f', 0) + "грн");
}

void MainWindow::onOrderFinished()
{
    resultPage->showOrder(cartItems);
    stack->setCurrentWidget(resultPage);
}

void MainWindow::clearCart()
{
    QLayoutItem *child;
    while((child = cartItemsLayout->takeAt(0)) != nullptr)
    {
        if(child->widget()) delete child->widget();
        delete child;
    }

    cartItems.clear();

    for(auto &pair : productCards)
    {
        pair.second->reset();
    }

    updateCartUI();
    updateTotalPrice();

    cartItemsLayout->addStretch();
}

MainWindow::~MainWindow()
{
    for(auto p : products)
    {
        delete p;
    }
    products.clear();
}