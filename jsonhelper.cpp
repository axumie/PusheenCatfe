#include "jsonhelper.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDir>

std::vector<Product*> loadProducts()
{
    std::vector<Product*> products;

    QFile file("products.json");
    if(!file.open(QIODevice::ReadOnly))
        return products;
    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonArray array = doc.array();


    for(const QJsonValue &val : array)
    {
        QJsonObject obj = val.toObject();

        QString image = obj["image"].toString();

        Product* p = new Product(
            obj["id"].toInt(),
            obj["name"].toString(),
            obj["description"].toString(),
            obj["price"].toDouble(),
            obj["image"].toString()
            );
        p->setAvailable(obj["available"].toBool());
        products.push_back(p);
    }
    return products;
}

void saveProduct(const std::vector<Product*>& products)
{
    QJsonArray array;

    for(auto p : products)
    {
        QJsonObject obj;
        obj["id"] = p->getId();
        obj["name"] = p->getName();
        obj["description"] = p->getDescription();
        obj["price"] = p->getPrice();
        obj["image"] = p->getImage();
        obj["available"] = p->isAvailable();

        array.append(obj);
    }

    QJsonDocument doc(array);

    QFile file("products.json");
    if(!file.open(QIODevice::WriteOnly)) return;

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}