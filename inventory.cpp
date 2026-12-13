#include "inventory.h"

#include <algorithm>   // std::sort, std::find_if, std::copy_if
#include <iterator>    // std::back_inserter

// Constructor. The part after ':' is the member initializer list:
// it sets mMaxWeight BEFORE the body runs.
Inventory::Inventory(double maxWeight)
    : mMaxWeight(maxWeight)
{
}

// The return type is written Inventory::AddResult because AddResult lives inside the class.
Inventory::AddResult Inventory::add(const Item& item)
{
    // Rule 1: never go over the weight limit.
    const double addedWeight = item.weight * item.quantity;
    if (totalWeight() + addedWeight > mMaxWeight)
    {
        return AddResult::TooHeavy;
    }

    // Rule 2: same name -> stack onto the existing entry (it keeps its own weight/value/category).
    const int index = findIndex(item.name);
    if (index != -1)
    {
        mItems[index].quantity += item.quantity;
        return AddResult::Stacked;
    }

    mItems.push_back(item);
    return AddResult::Added;
}

bool Inventory::remove(const std::string& name, int amount)
{
    // The class checks its own input: it doesn't trust the caller.
    const int index = findIndex(name);
    if (index == -1 || amount < 1 || amount > mItems[index].quantity)
    {
        return false;
    }

    if (amount == mItems[index].quantity)
    {
        mItems.erase(mItems.begin() + index);
    }
    else
    {
        mItems[index].quantity -= amount;
    }
    return true;
}

int Inventory::removeWorthless()
{
    const auto removed = std::erase_if(mItems, [](const Item& item) { return item.value == 0; });
    return static_cast<int>(removed);
}

void Inventory::sort(SortKey key)
{
    switch (key)
    {
    case SortKey::Name:
        std::sort(mItems.begin(), mItems.end(),
            [](const Item& a, const Item& b) { return a.name < b.name; });
        break;
    case SortKey::Value:
        std::sort(mItems.begin(), mItems.end(),
            [](const Item& a, const Item& b) { return a.value > b.value; });
        break;
    case SortKey::Weight:
        std::sort(mItems.begin(), mItems.end(),
            [](const Item& a, const Item& b) { return a.weight > b.weight; });
        break;
    case SortKey::Category:
        std::sort(mItems.begin(), mItems.end(),
            [](const Item& a, const Item& b)
            {
                if (a.category != b.category)
                {
                    return a.category < b.category;
                }
                return a.name < b.name;
            });
        break;
    }
}

// Returns the ADDRESS of the item inside the vector, or nullptr ("points to nothing").
const Item* Inventory::find(const std::string& name) const
{
    const int index = findIndex(name);
    if (index == -1)
    {
        return nullptr;
    }
    return &mItems[index];   // & = "address of"
}

std::vector<Item> Inventory::itemsInCategory(Category category) const
{
    std::vector<Item> matches;
    std::copy_if(mItems.begin(), mItems.end(), std::back_inserter(matches),
        [category](const Item& item) { return item.category == category; });
    return matches;
}

// Read-only access to the whole list: callers can look but not change it.
const std::vector<Item>& Inventory::items() const
{
    return mItems;
}

double Inventory::totalWeight() const
{
    return ::totalWeight(mItems);   // :: = the GLOBAL totalWeight from item.h, not this member function
}

long long Inventory::totalValue() const
{
    return ::totalValue(mItems);
}

double Inventory::maxWeight() const
{
    return mMaxWeight;
}

int Inventory::findIndex(const std::string& name) const
{
    const auto it = std::find_if(mItems.begin(), mItems.end(),
        [&name](const Item& item) { return equalsIgnoreCase(item.name, name); });

    if (it == mItems.end())
    {
        return -1;
    }
    return static_cast<int>(it - mItems.begin());
}