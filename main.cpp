#include "console.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Item
{
	std::string name;
	int quantity = 1;
	double weight = 0.0;
	int value = 0;
};

constexpr std::size_t MaxNameLength = 15;

void addItem(std::vector<Item>& items);

void printInventory(const std::vector<Item>& items);
double totalWeight(const std::vector<Item>& items);
int totalValue(const std::vector<Item>& items);
int heaviestIndex(const std::vector<Item>& items);

int main()
{
	std::vector<Item> inventory = {
		{ "Health Potion", 3, 0.5, 25 },
		{ "Iron Sword", 1, 4.0, 150 },
		{ "Arrow", 40, 0.05, 1 },
		{ "Leather Armor", 1, 6.5, 90 },
		{ "Shield", 1, 10.0, 180 }
	};

	bool running = true;

	while (running)
	{
		std::cout << "\n=== Inventory Manager ===\n"
			<< "1. Show inventory\n"
			<< "2. Add item\n"
			<< "0. Quit\n";
		const int choice = console::readInt("> ", 0, 2);
		switch (choice)
		{
		case 1:
			printInventory(inventory);
			break;
		case 2:
			addItem(inventory);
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
	
	std::cout << std::left << std::setw(16) << "Name"
			  << std::right << std::setw(5) << "Qty"
			  << std::setw(10) << "Weight"
			  << std::setw(8) << "Value" << '\n';
	std::cout << std::string(39, '-') << '\n';

	std::cout << std::fixed << std::setprecision(2);
	
	for (const Item& item : items)
	{
		std::cout << std::left << std::setw(16) << item.name
				  << std::right << std::setw(5) << item.quantity
				  << std::setw(10) << item.weight
				  << std::setw(8) << item.value << '\n';
	}
	
	std::cout << std::string(39, '-') << '\n';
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

	items.push_back(item);
	std::cout << "Added " << item.quantity << " x " << item.name << ".\n";
}