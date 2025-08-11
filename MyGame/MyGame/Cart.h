#pragma once
#include "ProductsClass.h"
#include <vector>

class Cart
{
public:
    void AddItem(const Product& product, int quantity);
    void RemoveItemByName(const std::string& name);
    void Clear();

    int GetItemCount() const;
    const Product& GetProductAt(int index) const;
    int GetQuantityAt(int index) const;
    std::vector<std::pair<Product, int>> GetItems() const;

private:
    std::vector<std::pair<Product, int>> _items;
};
