#include "item.h"

#include <cctype>   // std::tolower

// Turns a Category into text for printing.
std::string categoryName(Category category)
{
    switch (category)
    {
    case Category::Weapon:
        return "Weapon";
    case Category::Armor:
        return "Armor";
    case Category::Consumable:
        return "Consumable";
    case Category::Material:
        return "Material";
    case Category::Misc:
        return "Misc";
    }
    return "Unknown";   // only reached if someone forces an invalid value into a Category
}

std::optional<Category> categoryFromName(const std::string& name)
{
    const Category all[] = { Category::Weapon, Category::Armor, Category::Consumable,
                             Category::Material, Category::Misc };
    for (const Category category : all)
    {
        if (categoryName(category) == name)
        {
            return category;
        }
    }
    return std::nullopt;
}


// True if a and b contain the same letters, ignoring upper/lower case ("arrow" == "Arrow").
bool equalsIgnoreCase(const std::string& a, const std::string& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        // The cast to unsigned char is required: std::tolower on a negative char is undefined behavior.
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
        {
            return false;
        }
    }
    return true;
}

// Sum of weight x quantity for every item.
double totalWeight(const std::vector<Item>& items)
{
    double total = 0.0;
    for (const Item& item : items)
    {
        total += item.weight * item.quantity;
    }
    return total;
}

// Sum of value x quantity for every item.
long long totalValue(const std::vector<Item>& items)
{
    long long total = 0;
    for (const Item& item : items)
    {
        total += static_cast<long long>(item.value) * item.quantity;
    }
    return total;
}

// Index of the item whose whole stack weighs the most, or -1 if the list is empty.
int heaviestIndex(const std::vector<Item>& items)
{
    double maxWeight = -1.0;   // below any real weight, so the first item always wins at first
    int maxIndex = -1;
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        const double weight = items[i].weight * items[i].quantity;
        if (weight > maxWeight)
        {
            maxWeight = weight;
            maxIndex = static_cast<int>(i);
        }
    }
    return maxIndex;
}