# UNO Game in C++

A console-based implementation of the UNO card game built using C++. The game allows a human player to compete against a computer-controlled opponent while demonstrating the practical use of data structures and algorithms such as **Stacks**, **Vectors**, **Graphs**, and **Adjacency Lists**.

---

## Features

* Complete UNO gameplay in the terminal
* Colored card display using ANSI escape codes
* Human vs Computer gameplay
* Draw Two stacking mechanism
* Skip and Reverse card support
* UNO declaration and penalty system
* Automatic deck reshuffling when the draw pile becomes empty
* Computer AI for card selection
* Card playability modeled using a Graph data structure
* Fisher-Yates shuffle algorithm for random card distribution

---

## Data Structures Used

### Stack

Used for:

* Draw Pile (Face Down Cards)
* Discard Pile (Face Up Cards)

```cpp
stack<Card> drawPile;
stack<Card> discardPile;
```

### Vector

Used for:

* Player Hand
* Computer Hand
* Complete Deck Storage
* Graph Adjacency List

```cpp
vector<Card> playerHand;
vector<Card> computerHand;
vector<vector<int>> adjList;
```

### Graph

A graph is built where:

* Each card represents a node.
* An edge exists if one card can legally be played on another card.

This graph helps the computer determine playable cards efficiently.

---

## Game Rules Implemented

### Number Cards

A card can be played if:

* The color matches the top discard card, OR
* The number matches the top discard card.

### Action Cards

Supported action cards:

* Skip
* Reverse
* Draw Two

A card can be played if:

* The color matches, OR
* The action type matches.

### Draw Two Stacking

When a Draw Two card is played:

* The next player must either:

  * Play another Draw Two card (stacking), OR
  * Draw all accumulated penalty cards.

Example:

```text
Player plays Draw Two
↓
Computer plays Draw Two
↓
Player must draw 4 cards
```

### UNO Rule

When a player reaches one card:

* They must declare UNO.
* If they fail to do so, they receive a penalty of two cards.

---

## Project Structure

```text
main.cpp
│
├── Card Structure
├── CardGraph Structure
├── Deck Generation
├── Shuffle Logic
├── Game State Management
├── Player Turn Logic
├── Computer AI Logic
├── UNO Validation
├── Draw/Discard Pile Management
└── Main Game Loop
```

---

## Algorithms Used

### Fisher-Yates Shuffle

Used to randomize the deck.

Time Complexity:

```text
O(n)
```

### Graph-Based Playability Search

Used by the computer player to identify valid moves.

Time Complexity:

```text
O(V + E)
```

where:

* V = Number of cards (nodes)
* E = Playability relationships (edges)

---

## How to Compile

Using g++:

```bash
g++ main.cpp -o uno
```

---

## How to Run

Windows:

```bash
uno.exe
```

Linux / macOS:

```bash
./uno
```

---

## Sample Gameplay

```text
############################################################
#                     UNO GAME                            #
############################################################

DISCARD TOP : [Blue 5]

YOUR HAND:

[1] [Blue Draw2]
[2] [Red 5]
[3] [Yellow 8]

Enter card number to play:
```

---

## Concepts Demonstrated

This project demonstrates:

* Object-Oriented Programming (OOP)
* Graph Data Structures
* Stack Operations
* Vector Manipulation
* Game State Management
* AI Decision Making
* ANSI Terminal Formatting
* Randomization Techniques

---

## Future Improvements

* Multiplayer Support
* Wild Cards
* Wild Draw Four Cards
* Better AI Strategy
* Score Tracking System
* Save/Load Game Functionality
* Graphical User Interface (GUI)

---

## Author

Developed as a Data Structures & Algorithms project in C++ to demonstrate the practical implementation of:

* Stacks
* Graphs
* Vectors
* Adjacency Lists
* Game Logic Design
* Algorithmic Problem Solving
