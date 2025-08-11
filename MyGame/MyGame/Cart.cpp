#include "Cart.h"


void Cart::AddItem(const Product& product, int quantity)
{
    for (size_t i = 0; i < _items.size(); ++i)
    {
        if (_items[i].first.GetName() == product.GetName())
        {
            _items[i].second += quantity;
            return;
        }
    }

    _items.push_back(std::make_pair(product, quantity));
}

void Cart::RemoveItemByName(const std::string& name)
{
    for (size_t i = 0; i < _items.size(); ++i)
    {
        if (_items[i].first.GetName() == name)
        {
            if (_items[i].second > 1)
            {
                
                _items[i].second -= 1;
            }
            else
            {

                _items.erase(_items.begin() + i);
            }
            return;
        }
    }
}

int Cart::GetItemCount() const
{
    return static_cast<int>(_items.size());
}

const Product& Cart::GetProductAt(int index) const
{
    return _items[index].first;
}

int Cart::GetQuantityAt(int index) const
{
    return _items[index].second;
}

std::vector<std::pair<Product, int>> Cart::GetItems() const
{
    return _items;
}

void Cart::Clear()
{
    _items.clear();
}