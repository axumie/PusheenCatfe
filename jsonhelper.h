#pragma once
#ifndef JSONHELPER_H
#define JSONHELPER_H

#include <vector>
#include "product.h"

std::vector<Product*> loadProducts();
void saveProduct(const std::vector<Product*>& products);

#endif // JSONHELPER_H
