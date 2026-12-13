#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

// The kinds of item the inventory knows about.
enum class Category
{
    Weapon,
    Armor,
    Consumable,
    Material,
    Misc
};

// One stack of identical items, e.g. 40 arrows.
struct Item
{
    std::string name;
    int quantity = 1;
    double weight = 0.0;   // per item, in kg
    int value = 0;         // per item, in gold
    Category category = Category::Misc;
};

constexpr std::size_t MaxNameLength = 15;

std::string categoryName(Category category);
std::optional<Category> categoryFromName(const std::string& name);
bool equalsIgnoreCase(const std::string& a, const std::string& b);

// Helpers that work on any list of items (the whole inventory or a filtered copy).
double totalWeight(const std::vector<Item>& items);
long long totalValue(const std::vector<Item>& items);
int heaviestIndex(const std::vector<Item>& items);   // -1 if the list is empty