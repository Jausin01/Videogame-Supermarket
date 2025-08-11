#pragma once
#include <string>
#include "ProductCategory.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>

class Product
{
public:
    Product(std::string name, float price, ProductCategory category);

   
    std::string GetName() const;
    float GetPrice() const;
    ProductCategory GetCategory() const;
    std::string GetPrettyPrice() const;

private:
    std::string _name;
    std::string _pricePrettyName;
    float _price;
    ProductCategory _category;
};
