# HW1: Dungeon Adventure Game

Author: Chung-Yu Chang (張仲瑜)  
Student ID: 110612117

## Introduction
This project implements a text-based dungeon adventure game using Object-Oriented Programming (OOP) principles in C++. Players navigate through interconnected rooms, battle monsters, interact with NPCs, collect items, and manage their inventory in a quest to escape the dungeon.

## Methodology

### Part 1: Object-Oriented Design
- **Inheritance Hierarchy**: Designed a class structure with `Object` as the base class, inherited by `GameCharacter` (for `Player` and `Monster`) and `Item` classes
- **Encapsulation**: Each class manages its own state through private members with public getter/setter methods
- **Polymorphism**: Virtual `triggerEvent()` function implemented differently for Player, Monster, and NPC interactions

### Part 2: Game Architecture
- **Dungeon Management**: 
	- Three difficulty levels (Easy, Normal, Hard) affecting monster stats
	- Multiple interconnected rooms with various objects (monsters, NPCs, items)
	- Dynamic room navigation system (up/down/left/right)
- **Player System**:
	- Three character classes with different stats:
		- River Wizard: Balanced magic user (HP: 250, Mana: 100, Attack: 30, Defense: 10)
		- Fire Warrior: High-damage melee fighter (HP: 350, Mana: 50, Attack: 25, Defense: 30)
		- Gardener: Defensive tank (HP: 400, Mana: 80, Attack: 15, Defense: 50)
- **Combat System**: Turn-based battle mechanics with monsters of varying elemental types (fire, water, grass)
- **Inventory Management**: Equipment system for weapons, armor, and leggings; consumables (potions, food)

### Part 3: Game Features
- Room exploration with interactive objects (monsters, NPCs, items)
- Equipment and inventory system with item effects
- Gold-based economy for trading with NPCs
- Record keeping system for game state management
- Dynamic difficulty scaling based on player choice

## Implementation Details
- **Language**: C++ with STL containers (vector)
- **Development Environment**: Code::Blocks project
- **Design Patterns**:
	- Composition: Room contains vector of Object pointers
	- Aggregation: Player references current/previous Room
	- Association: Player interacts with Monster, NPC, and Item objects

### Class Structure
- `Object`: Base class for all game entities
- `GameCharacter`: Inherits from Object; manages health, mana, attack, defense
- `Player`: Inherits from GameCharacter; manages inventory, equipment, room navigation
- `Monster`: Inherits from GameCharacter; represents enemies with loot drops
- `NPC`: Inherits from Object; provides item trading functionality
- `Item`: Represents collectible/usable objects with various effects
- `Room`: Manages room connections and contained objects
- `Dungeon`: Main game controller handling game flow
- `Record`: Manages game state persistence

## Findings & Conclusion
- **OOP Benefits**: Inheritance and polymorphism significantly reduce code duplication and improve maintainability
- **Extensibility**: The modular design allows easy addition of new character classes, monsters, items, or room types
- **Game Balance**: Difficulty scaling through stat multipliers provides varied challenge levels
- **Code Organization**: Clear separation of concerns between game logic (Dungeon), entities (Player/Monster), and data structures (Room/Item) demonstrates solid software engineering principles
