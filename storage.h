#pragma once

#include "inventory.h"

#include <string>
#include <vector>

// Saving and loading an Inventory to/from a text file.
namespace storage
{
    enum class LoadStatus
    {
        Ok,          // file read (some lines may still have been skipped)
        NoFile,      // file doesn't exist or can't be opened (normal on the first run)
        BadHeader    // the file isn't an inventory save, or is from an unknown version
    };

    struct LoadReport
    {
        LoadStatus status = LoadStatus::Ok;
        int loaded = 0;                 // lines successfully added to the inventory
        std::vector<int> skippedLines;  // line numbers that were corrupted or broke a rule
    };

    bool saveInventory(const Inventory& inventory, const std::string& path);
    LoadReport loadInventory(Inventory& inventory, const std::string& path);
}