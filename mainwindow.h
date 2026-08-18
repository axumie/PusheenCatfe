#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTimer>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QScrollArea>
#include <QProgressBar>
#include <map>
#include "cartitem.h"
#include "admincard.h"
#include "product.h"
#include "productcard.h"
#include "resultpage.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

    QVBoxLayout *cartItemsLayout;
    QScrollArea *secscroll;
    QLabel *emptyLabel;
    QLabel *totalPriceLabel;
    QPushButton *confirmButton;

    QWidget *menuPage;
    QWidget *cartPage;
    QWidget *orderPage;
    QWidget *adminPage;
    QVBoxLayout *resultLayout;
    QStackedWidget *stack;

    QProgressBar *progressBar;
    QTimer *orderTimer;

    QVBoxLayout *adminLayout;
    QScrollArea *adminScroll;
    QVBoxLayout *adminCardsLayout;
    QPushButton *saveChangesBtn;

    std::map<int, CartItem*> cartItems;
    std::map<int, ProductCard*> productCards;
    std::map<Product*, double> pendingPrices;
    std::map<Product*, bool> pendingAvailability;

    int progressValue;
    void loadMenu();
    void addToCart(Product* product);
    void updateMenuCard(Product* product);
    void updateCartUI();
    void updateTotalPrice();
    void onOrderFinished();
    void clearCart();
    void openAdminPanel();
    ~MainWindow();
private:
    ResultPage *resultPage;
    std::vector<Product*> products;
};

#endif
