#include "storage.h"

#include <charconv>     // std::from_chars
#include <filesystem>   // std::filesystem::rename
#include <fstream>      // std::ifstream, std::ofstream
#include <optional>     // std::optional
#include <sstream>      // std::istringstream
#include <system_error> // std::error_code, std::errc

namespace
{
    // The first line of every save file. Bump the number if the format ever changes.
    const std::string FileHeader = "INVENTORY 1";

    // Separates the fields on a line. Item names may NOT contain it (addItem checks).
    constexpr char Separator = '|';

    // Converts the WHOLE text to a number. Fails on "", "12abc", "abc", out-of-range values.
    // Templates let one function work for both int and double.
    template <typename T>
    std::optional<T> parseNumber(const std::string& text)
    {
        T value = 0;
        const char* first = text.data();
        const char* last = text.data() + text.size();
        const auto [end, error] = std::from_chars(first, last, value);
        if (error != std::errc() || end != last)
        {
            return std::nullopt;
        }
        return value;
    }

    // Turns one line like "Arrow|40|0.05|1|Weapon" into an Item, or nullopt if anything is wrong.
    std::optional<Item> parseItem(const std::string& line)
    {
        std::vector<std::string> fields;
        std::istringstream stream(line);
        std::string field;
        while (std::getline(stream, field, Separator))   // read up to the next '|'
        {
            fields.push_back(field);
        }
        if (fields.size() != 5)
        {
            return std::nullopt;
        }

        const std::optional<int> quantity = parseNumber<int>(fields[1]);
        const std::optional<double> weight = parseNumber<double>(fields[2]);
        const std::optional<int> value = parseNumber<int>(fields[3]);
        const std::optional<Category> category = categoryFromName(fields[4]);
        if (!quantity || !weight || !value || !category)
        {
            return std::nullopt;
        }

        Item item;
        item.name = fields[0];
        item.quantity = *quantity;   // * = "the value inside the optional"
        item.weight = *weight;
        item.value = *value;
        item.category = *category;

        // Same limits as addItem: a file can be edited by hand, so never trust it.
        if (item.name.empty() || item.name.size() > MaxNameLength
            || item.quantity < 1 || item.weight < 0.0 || item.value < 0)
        {
            return std::nullopt;
        }
        return item;
    }
}

namespace storage
{
    bool saveInventory(const Inventory& inventory, const std::string& path)
    {
        // Write to a temporary file first, so a crash mid-save can't destroy the old save.
        const std::string tempPath = path + ".tmp";
        {
            std::ofstream file(tempPath);
            if (!file)
            {
                return false;
            }

            file << FileHeader << '\n';
            for (const Item& item : inventory.items())
            {
                file << item.name << Separator
                    << item.quantity << Separator
                    << item.weight << Separator
                    << item.value << Separator
                    << categoryName(item.category) << '\n';
            }

            if (!file)   // did any write fail (disk full, etc.)?
            {
                return false;
            }
        }   // file is closed here, at the end of its scope

        // Replace the old save with the new one in a single step.
        std::error_code error;
        std::filesystem::rename(tempPath, path, error);
        return !error;
    }

    LoadReport loadInventory(Inventory& inventory, const std::string& path)
    {
        LoadReport report;

        std::ifstream file(path);
        if (!file)
        {
            report.status = LoadStatus::NoFile;
            return report;
        }

        std::string line;
        if (!std::getline(file, line) || line != FileHeader)
        {
            report.status = LoadStatus::BadHeader;
            return report;
        }

        int lineNumber = 1;
        while (std::getline(file, line))
        {
            ++lineNumber;
            if (line.empty())
            {
                continue;   // ignore blank lines
            }

            // Every item goes through add(), so a save file can't break the inventory's rules either.
            const std::optional<Item> item = parseItem(line);
            if (!item || inventory.add(*item) == Inventory::AddResult::TooHeavy)
            {
                report.skippedLines.push_back(lineNumber);
                continue;
            }
            ++report.loaded;
        }
        return report;
    }
}