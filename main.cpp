#include "console.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

enum class Category
{
	Weapon,
	Armor,
	Consumable,
	Material,
	Misc
};

struct Item
{
	std::string name;
	int quantity = 1;
	double weight = 0.0;
	int value = 0;
	Category category = Category::Misc;
};

constexpr std::size_t MaxNameLength = 15;

void addItem(std::vector<Item>& items);

void findItem(const std::vector<Item>& items);
void removeItem(std::vector<Item>& items);
void removeWorthlessItems(std::vector<Item>& items);
int findItemIndex(const std::vector<Item>& items, const std::string& name);
bool equalsIgnoreCase(const std::string& a, const std::string& b);

void printInventory(const std::vector<Item>& items);
double totalWeight(const std::vector<Item>& items);
int totalValue(const std::vector<Item>& items);
int heaviestIndex(const std::vector<Item>& items);

std::string categoryName(Category category);
Category readCategory();
void sortInventory(std::vector<Item>& items);
void filterByCategory(const std::vector<Item>& items);

int main()
{
	std::vector<Item> inventory = {
		{ "Health Potion", 3, 0.5, 25, Category::Consumable },
		{ "Iron Sword", 1, 4.0, 150, Category::Weapon },
		{ "Arrow", 40, 0.05, 1, Category::Weapon },
		{ "Leather Armor", 1, 6.5, 90, Category::Armor },
		{ "Shield", 1, 10.0, 180, Category::Armor },
		{ "Rusty Nail", 5, 0.01, 0, Category::Material },
		{ "Pebble", 3, 0.1, 0, Category::Misc },
		{ "Apple", 2, 0.2, 2, Category::Consumable }
	};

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
			<< "0. Quit\n";
		const int choice = console::readInt("> ", 0, 7);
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
		case 0:
			running = false;
			break;
		default:
			break;
		}
	}
	std::cout << "Bye!\n";
	return 0;
}

void printInventory(const std::vector<Item>& items)
{
	if (items.empty())
	{
		std::cout << "The inventory is empty.\n";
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
		std::cout << "\nHeaviest item: " << items[heaviest].name << '\n';
	}
}

double totalWeight(const std::vector<Item>& items)
{
	double total = 0.0;
	for (const Item& item : items)
	{
		total += item.weight * item.quantity;
	}
	return total;
}

int totalValue(const std::vector<Item>& items)
{
	int total = 0;
	for (const Item& item : items)
	{
		total += item.value * item.quantity;
	}
	return total;
}

int heaviestIndex(const std::vector<Item>& items)
{
	double maxWeight = -1.0;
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

void addItem(std::vector<Item>& items)
{
	Item item;
	
	item.name = console::readLine("Name: ");
	while (item.name.empty() || item.name.size() > MaxNameLength)
	{
		std::cout << "The name must be 1 to " << MaxNameLength << " characters.\n";
		item.name = console::readLine("Name: ");
	}

	item.quantity = console::readInt("Quantity: ", 1, 9999);
	item.weight = console::readDouble("Weight per item (kg): ", 0.0, 1000.0);
	item.value = console::readInt("Value per item (gold): ", 0, 1000000);

	item.category = readCategory();
	items.push_back(item);
	std::cout << "Added " << item.quantity << " x " << item.name << ".\n";
}

bool equalsIgnoreCase(const std::string& a, const std::string& b)
{
	if (a.size() != b.size())
	{
		return false;
	}
	for (std::size_t i = 0; i < a.size(); ++i)
	{
		if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
		{
			return false;
		}
	}
	return true;
}

int findItemIndex(const std::vector<Item>& items, const std::string& name)
{
	const auto it = std::find_if(items.begin(), items.end(),
        [&name](const Item& item) { return equalsIgnoreCase(item.name, name); });

	if (it == items.end())
	{
		return -1;
	}
	return static_cast<int>(it - items.begin());
}

void findItem(const std::vector<Item>& items)
{
	const std::string name = console::readLine("Name to find: ");
	const int index = findItemIndex(items, name);
	if (index == -1)
	{
		std::cout << "No item called \"" << name << "\".\n";
		return;
	}
	
	const Item& item = items[index];
	std::cout << item.name << ": " << item.quantity << " x " << item.weight << " kg, " << item.value << " gold each\n";
}

void removeItem(std::vector<Item>& items)
{
	if (items.empty())
	{
		std::cout << "The inventory is empty.\n";
		return;
	}

	const std::string name = console::readLine("Name of the item to remove: ");
	const int index = findItemIndex(items, name);
	if (index == -1)
	{
		std::cout << "No item called \"" << name << "\".\n";
		return;
	}

	Item& item = items[index];
	const int amount = console::readInt("How many to remove (1-" + std::to_string(item.quantity) + "): ", 1, item.quantity);

	if (amount == item.quantity)
	{
		const std::string removedName = item.name;
		items.erase(items.begin() + index);
		std::cout << "Removed all " << removedName << ".\n";
	}
	else
	{
		item.quantity -= amount;
		std::cout << "Removed " << amount << " x " << item.name << ", " << item.quantity << " left.\n";
	}
}

void removeWorthlessItems(std::vector<Item>& items)
{
	const auto removed = std::erase_if(items, [](const Item& item) { return item.value == 0; });
	std::cout << "Removed " << removed << " worthless item type(s).\n";
}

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
	return "Unknown";
}

Category readCategory()
{
	std::cout << "Categories: 0 Weapon, 1 Armor, 2 Consumable, 3 Material, 4 Misc\n";
	const int number = console::readInt("Category: ", 0, 4);
	return static_cast<Category>(number);
}

void sortInventory(std::vector<Item>& items)
{
	std::cout << "Sort by: 1 Name, 2 Value (highest first), 3 Weight (heaviest first), 4 Category -> Name \n";
	const int choice = console::readInt("> ", 1, 4);

	switch (choice)
	{
	case 1:
		std::sort(items.begin(), items.end(),
			[](const Item& a, const Item& b) { return a.name < b.name;});
			break;
	case 2:
		std::sort(items.begin(), items.end(),
			[](const Item& a, const Item& b) { return a.value > b.value;});
		break;
	case 3:
		std::sort(items.begin(), items.end(),
			[](const Item& a, const Item& b) { return a.weight > b.weight;});
		break;
	case 4:
		std::sort(items.begin(), items.end(),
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
	std::cout << "Sorted.\n";
	printInventory(items);
}

void filterByCategory(const std::vector<Item>& items)
{
	const Category wanted = readCategory();

	std::vector<Item> matches;
	std::copy_if(items.begin(), items.end(), std::back_inserter(matches),
		[wanted](const Item& item)
		{
			return item.category == wanted;
		});
	if (matches.empty())
	{
		std::cout << "No items in category " << categoryName(wanted) << ".\n";
		return;
	}
	printInventory(matches);

}