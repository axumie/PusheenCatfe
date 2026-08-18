#include "product.h"

Product::Product(int id, const QString& name, const QString& desc, const double price, const QString& image)
    : id(id), name(name), description(desc), price(price), imagePath(image) {}

int Product::getId() const {return id; }
double Product::getPrice() const {return price; }
void Product::setPrice(double newprice) {price = newprice; }
QString Product::getName() const { return name; }
QString Product::getDescription() const { return description; }
QString Product::getImage() const { return imagePath; }
bool Product::isAvailable() const { return available; }
void Product::setAvailable(bool value) { available = value; }

