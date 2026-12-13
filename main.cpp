#include "console.h"
#include "inventory.h"
#include "item.h"
#include "storage.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// User-interface functions: they talk to the user, the Inventory class enforces the rules.
void printItems(const std::vector<Item>& items);
void printInventory(const Inventory& inventory);
void addItem(Inventory& inventory);
void findItem(const Inventory& inventory);
void removeItem(Inventory& inventory);
void removeWorthlessItems(Inventory& inventory);
void sortInventory(Inventory& inventory);
void filterByCategory(const Inventory& inventory);
Category readCategory();
void reportAdd(Inventory::AddResult result, const Item& item);
void loadOrCreate(Inventory& inventory);
void saveAndReport(const Inventory& inventory);

const std::string SaveFile = "inventory.txt";

int main()
{
    Inventory inventory(50.0);   // the player can carry at most 50 kg

    loadOrCreate(inventory);

    bool running = true;
    while (running)
    {
        std::cout << "\n=== Inventory Manager ===\n"
            << "1. Show inventory\n"
            << "2. Add item\n"
            << "3. Find item\n"
            << "4. Remove item\n"
            << "5. Remove worthless items\n"
            << "6. Sort inventory\n"
            << "7. Filter by category\n"
            << "8. Save\n"
            << "0. Quit\n";

        const int choice = console::readInt("> ", 0, 8);
        switch (choice)
        {
        case 1:
            printInventory(inventory);
            break;
        case 2:
            addItem(inventory);
            break;
        case 3:
            findItem(inventory);
            break;
        case 4:
            removeItem(inventory);
            break;
        case 5:
            removeWorthlessItems(inventory);
            break;
        case 6:
            sortInventory(inventory);
            break;
        case 7:
            filterByCategory(inventory);
            break;
        case 8:
            saveAndReport(inventory);
            break;
        case 0:
            saveAndReport(inventory);   // auto-save on quit
            running = false;
            break;
        default:
            break;
        }
    }

    std::cout << "Bye!\n";
    return 0;
}

// Prints any list of items as a table (the whole inventory or a filtered copy).
void printItems(const std::vector<Item>& items)
{
    if (items.empty())
    {
        std::cout << "No items.\n";
        return;
    }

    std::cout << std::left << std::setw(16) << "Name" << std::setw(12) << "Category"
        << std::right << std::setw(5) << "Qty" << std::setw(10) << "Weight" << std::setw(8) << "Value" << '\n';
    std::cout << std::string(51, '-') << '\n';

    std::cout << std::fixed << std::setprecision(2);
    for (const Item& item : items)
    {
        std::cout << std::left << std::setw(16) << item.name << std::setw(12) << categoryName(item.category)
            << std::right << std::setw(5) << item.quantity << std::setw(10) << item.weight
            << std::setw(8) << item.value << '\n';
    }
    std::cout << std::string(51, '-') << '\n';
    std::cout << items.size() << " item types, total weight " << totalWeight(items)
        << " kg, total value " << totalValue(items) << " gold\n";
    std::cout << std::defaultfloat << std::setprecision(6);

    const int heaviest = heaviestIndex(items);
    if (heaviest != -1)
    {
        std::cout << "Heaviest item: " << items[heaviest].name << '\n';
    }
}

// Prints the whole inventory plus how full it is.
void printInventory(const Inventory& inventory)
{
    printItems(inventory.items());
    std::cout << std::fixed << std::setprecision(2)
        << "Carrying " << inventory.totalWeight() << " / " << inventory.maxWeight() << " kg\n"
        << std::defaultfloat << std::setprecision(6);
}

void addItem(Inventory& inventory)
{
    Item item;

    item.name = console::readLine("Name: ");
    while (item.name.empty() || item.name.size() > MaxNameLength || item.name.find('|') != std::string::npos)
    {
        std::cout << "The name must be 1 to " << MaxNameLength << " characters, without '|'.\n";
        item.name = console::readLine("Name: ");
    }

    item.quantity = console::readInt("Quantity: ", 1, 9999);
    item.weight = console::readDouble("Weight per item (kg): ", 0.0, 1000.0);
    item.value = console::readInt("Value per item (gold): ", 0, 1000000);
    item.category = readCategory();

    reportAdd(inventory.add(item), item);
}

// Tells the user what add() did. The class decides, the UI reports.
void reportAdd(Inventory::AddResult result, const Item& item)
{
    switch (result)
    {
    case Inventory::AddResult::Added:
        std::cout << "Added " << item.quantity << " x " << item.name << ".\n";
        break;
    case Inventory::AddResult::Stacked:
        std::cout << "Stacked " << item.quantity << " more " << item.name << " onto the existing stack.\n";
        break;
    case Inventory::AddResult::TooHeavy:
        std::cout << "Too heavy! " << item.name << " would go over the weight limit.\n";
        break;
    }
}

void findItem(const Inventory& inventory)
{
    const std::string name = console::readLine("Name to find: ");
    const Item* item = inventory.find(name);   // a pointer: the address of the item, or nullptr
    if (item == nullptr)
    {
        std::cout << "No item called \"" << name << "\".\n";
        return;
    }
    // -> reaches a member through a pointer (item->name is the same as (*item).name)
    std::cout << item->name << ": " << item->quantity << " x " << item->weight << " kg, "
        << item->value << " gold each (" << categoryName(item->category) << ")\n";
}

void removeItem(Inventory& inventory)
{
    const std::string name = console::readLine("Name of the item to remove: ");
    const Item* item = inventory.find(name);
    if (item == nullptr)
    {
        std::cout << "No item called \"" << name << "\".\n";
        return;
    }

    // Copy what we need now: after remove(), the pointer may point at a destroyed item.
    const std::string itemName = item->name;
    const int quantity = item->quantity;

    const int amount = console::readInt("How many to remove (1-" + std::to_string(quantity) + "): ", 1, quantity);
    inventory.remove(itemName, amount);

    if (amount == quantity)
    {
        std::cout << "Removed all " << itemName << ".\n";
    }
    else
    {
        std::cout << "Removed " << amount << " x " << itemName << ", " << quantity - amount << " left.\n";
    }
}

void removeWorthlessItems(Inventory& inventory)
{
    const int removed = inventory.removeWorthless();
    std::cout << "Removed " << removed << " worthless item type(s).\n";
}

void sortInventory(Inventory& inventory)
{
    std::cout << "Sort by: 1 Name, 2 Value (highest first), 3 Weight (heaviest first), 4 Category then name\n";
    const int choice = console::readInt("> ", 1, 4);

    // Menu numbers 1-4 match SortKey values 0-3, so subtract 1.
    inventory.sort(static_cast<Inventory::SortKey>(choice - 1));
    std::cout << "Sorted.\n";
    printInventory(inventory);
}

void filterByCategory(const Inventory& inventory)
{
    const Category wanted = readCategory();
    const std::vector<Item> matches = inventory.itemsInCategory(wanted);
    if (matches.empty())
    {
        std::cout << "No items in category " << categoryName(wanted) << ".\n";
        return;
    }
    printItems(matches);
}

Category readCategory()
{
    std::cout << "Categories: 0 Weapon, 1 Armor, 2 Consumable, 3 Material, 4 Misc\n";
    const int number = console::readInt("Category: ", 0, 4);
    return static_cast<Category>(number);
}

// Loads the save file; on the very first run (no file yet) creates the starting items instead.
void loadOrCreate(Inventory& inventory)
{
    const storage::LoadReport report = storage::loadInventory(inventory, SaveFile);

    switch (report.status)
    {
    case storage::LoadStatus::Ok:
        std::cout << "Loaded " << report.loaded << " line(s) from " << SaveFile << ".\n";
        for (const int line : report.skippedLines)
        {
            std::cout << "Warning: skipped line " << line << " (corrupted or over the weight limit).\n";
        }
        break;
    case storage::LoadStatus::NoFile:
        std::cout << "No save file yet, starting with default items.\n";
        inventory.add({ "Health Potion", 3, 0.5, 25, Category::Consumable });
        inventory.add({ "Iron Sword", 1, 4.0, 150, Category::Weapon });
        inventory.add({ "Arrow", 40, 0.05, 1, Category::Weapon });
        inventory.add({ "Leather Armor", 1, 6.5, 90, Category::Armor });
        inventory.add({ "Shield", 1, 10.0, 180, Category::Armor });
        inventory.add({ "Rusty Nail", 5, 0.01, 0, Category::Material });
        inventory.add({ "Pebble", 3, 0.1, 0, Category::Misc });
        inventory.add({ "Apple", 2, 0.2, 2, Category::Consumable });
        break;
    case storage::LoadStatus::BadHeader:
        // Don't overwrite a file we don't understand: it may be someone's real data.
        std::cout << SaveFile << " is not a valid save file. Fix or delete it, then restart.\n";
        std::exit(1);
    }
}

// Saves and tells the user whether it worked.
void saveAndReport(const Inventory& inventory)
{
    if (storage::saveInventory(inventory, SaveFile))
    {
        std::cout << "Saved to " << SaveFile << ".\n";
    }
    else
    {
        std::cout << "Could not save to " << SaveFile << "!\n";
    }
}