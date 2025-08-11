#include "ProductsClass.h"

Product::Product(std::string name, float price, ProductCategory category)
    : _name(name), _price(price), _category(category)
{
    _pricePrettyName = "$" + std::to_string(price);
    int decimalIndex = _pricePrettyName.find('.');
    _pricePrettyName = _pricePrettyName.substr(0, decimalIndex + 3);
}

std::string Product::GetName() const
{
    return _name;
}

float Product::GetPrice() const
{
    return _price;
}

ProductCategory Product::GetCategory() const
{
    return _category;
}

std::string Product::GetPrettyPrice() const
{
    return _pricePrettyName;
}

