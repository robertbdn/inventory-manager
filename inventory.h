#pragma once

#include "item.h"

#include <string>
#include <vector>

// An inventory that enforces its own rules:
//  - items with the same name (ignoring case) stack into one entry
//  - the total weight can never go above the weight limit
class Inventory
{
public:   // everything below can be used by any code
    // What happened when we tried to add an item.
    enum class AddResult
    {
        Added,      // new entry in the list
        Stacked,    // merged into an existing entry
        TooHeavy    // rejected: it would break the weight limit
    };

    enum class SortKey
    {
        Name,
        Value,
        Weight,
        Category
    };

    explicit Inventory(double maxWeight);   // constructor: runs when an Inventory is created

    // Functions that CHANGE the inventory (no const at the end)
    AddResult add(const Item& item);
    bool remove(const std::string& name, int amount);   // false if not found or amount is invalid
    int removeWorthless();                               // returns how many entries were removed
    void sort(SortKey key);

    // Functions that only READ it (const at the end = "promise not to change anything")
    const Item* find(const std::string& name) const;    // nullptr if not found
    std::vector<Item> itemsInCategory(Category category) const;
    const std::vector<Item>& items() const;

    double totalWeight() const;
    long long totalValue() const;
    double maxWeight() const;

private:  // everything below is visible ONLY inside Inventory's own functions
    int findIndex(const std::string& name) const;       // -1 if not found

    std::vector<Item> mItems;    // "m" prefix = member variable
    double mMaxWeight = 0.0;
};