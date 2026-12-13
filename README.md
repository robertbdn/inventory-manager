# Inventory Manager

A console inventory system for an RPG, written in modern C++ (C++20). Items stack, the inventory enforces a weight limit, and everything is saved to a versioned file that survives corrupted edits.

![Screenshot](docs/screenshot.png)

## Features
- Add, find (case-insensitive), and remove items, partially or completely
- Automatic stacking of items with the same name
- Weight limit enforced by the `Inventory` class (50 kg)
- Sort by name, value, weight, or category; filter by category
- Save/load to a text file, with auto-save on quit
- Corrupted save lines are skipped and reported by line number instead of crashing

## Build and run
- Windows, Visual Studio 2022+, C++20, warnings at `/W4` treated as errors (`/WX`)
- Open the solution and press Ctrl+F5, or download the `.exe` from [Releases](../../releases)

## Project structure
| File | Responsibility |
|---|---|
| `item.h/.cpp` | `Item` data, `Category` enum, helpers for item lists |
| `inventory.h/.cpp` | `Inventory` class: owns the items, enforces the rules |
| `storage.h/.cpp` | Saving and loading the file format |
| `console.h/.cpp` | Safe keyboard input |
| `main.cpp` | User interface only: menus and printing |

## Save file format
```
INVENTORY 1
Health Potion|3|0.5|25|Consumable
```
The first line is a header with a format version. Each item is one line, with fields separated by `|`.

## Design decisions
- **Rules live in the class, not the UI.** `mItems` is private, so the only way to change the inventory is through `add()`/`remove()`, which enforce stacking and the weight limit. Even loading from the file goes through `add()`.
- **The class returns results; the UI prints.** `add()` returns an `AddResult` instead of printing, so the class could be reused behind a graphical UI.
- **Categories are saved by name, not by number**, so reordering the enum can't silently corrupt old saves.
- **Safe saving:** the game writes to a temporary file, then renames it over the old save, so a crash mid-save never destroys the previous save.
- **Never trust the file:** every field is parsed with `std::from_chars` (no exceptions, rejects `"12abc"`) and validated with the same limits as keyboard input.
- **Stacking keeps the existing item's stats.** Adding "arrow" with a different weight stacks onto "Arrow" and keeps the original weight. A stricter version would only stack identical items.

## Bugs I hit (and what they taught me)
- **Erasing while looping:** removing elements in an index loop skipped the element after each erased one (`{5,0,0,7}` → `5 0 7`). Fixed with `std::erase_if`.
- **Dangling reference:** reading `item.name` after `erase()` used a destroyed element. Fixed by copying the name before erasing.
- **Integer overflow:** 9999 items × 1,000,000 gold exceeds `int`'s maximum and gave a garbage total. Fixed with `long long`, casting *before* the multiplication.
- **Unused variable caught by `/W4 /WX`:** the chosen category was read but never stored, so every new item became Misc. The warning found a real bug.

## What I learned
Classes and encapsulation, `const` member functions, pointers and `nullptr`, `std::optional`, iterators and STL algorithms (`find_if`, `sort`, `copy_if`, `erase_if`), lambdas and captures, `enum class`, file I/O with RAII, defensive parsing, and splitting a project into files with clear responsibilities.

## What I'd do next
- Unit tests for `Inventory` and the parser
- A maximum stack size per item
- Equipment slots (equip/unequip weapons and armor)