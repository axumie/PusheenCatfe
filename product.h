#ifndef PRODUCT_H
#define PRODUCT_H

#include <QString>

class Product
{
public:
    Product(int id, const QString& name, const QString& desc, double price, const QString& image);

    int getId() const;
    double getPrice() const;
    void setPrice(double newprice);
    QString getName() const;
    QString getDescription() const;
    QString getImage() const;
    bool isAvailable() const;
    void setAvailable(bool value);

private:
    int id;
    QString name;
    QString description;
    double price;
    QString imagePath;
    bool available;
};

#endif