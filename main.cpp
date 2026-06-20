#include <iostream>
#include <stack>
#include <queue>
#include <string>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>

using namespace std;

// Color and Type of Cards(Machine Readable color and type)

enum Color { RED, GREEN, BLUE, YELLOW, NONE_COLOR };
enum Type  { NUMBER, SKIP, REVERSE, DRAW_TWO };

// Method that will print the corresponding color of the Card in enum
// It takes the color/type(machine readable) and converts it into human readable

string colorName(Color c) {
    switch (c) {
        case RED:    return "Red";
        case GREEN:  return "Green";
        case BLUE:   return "Blue";
        case YELLOW: return "Yellow";
        default:     return "?";
    }
}

// Method that will give color to cards(Blue 0 appears to be blue)

string colorCode(Color c) {
    // ANSI color codes for CLI
    switch (c) {
        case RED:    return "\033[31m";
        case GREEN:  return "\033[32m";
        case BLUE:   return "\033[34m";
        case YELLOW: return "\033[33m";
        default:     return "\033[0m";
    }
}

// Reset/Bold the color theme

const string RESET = "\033[0m";
const string BOLD  = "\033[1m";

// Card Structure

struct Card {
    Color color;
    Type  type;
    int   number; // 0-9 for NUMBER cards, -1 for action cards

    // label() will return the text name of a card as a string

    string label() const {
        string s;
        if (type == NUMBER)   s = to_string(number); // number(0-9) to string
        else if (type == SKIP)     s = "Skip";
        else if (type == REVERSE)  s = "Reverse";
        else if (type == DRAW_TWO) s = "Draw2";
        return s;
    }

    // This method will display the card(number + color)

    string display() const {
        return colorCode(color) + BOLD + "[" + colorName(color) + " " + label() + "]" + RESET;
    }

    // Can this card be played on top or not?

    bool canPlayOn(const Card& top) const {
        if (color == top.color) 
            return true;                   
        if (type == NUMBER && top.type == NUMBER && number == top.number) 
            return true; 
        if (type != NUMBER && top.type == type) 
            return true;  

        return false;
    }
};

// Card Playibility (Use of Graphs)

struct CardGraph {
    int numCards;
    vector<vector<int>> adjList; 

    CardGraph() : numCards(0) {}

    //     CardGraph() {
    //     numCards = 0;
    // }

    // Build the graph for all 100 cards
    void build(const vector<Card>& cards) {
        numCards = (int)cards.size();
        adjList.assign(numCards, vector<int>());

        for (int i = 0; i < numCards; ++i)
            for (int j = 0; j < numCards; ++j)
                if (i != j && cards[j].canPlayOn(cards[i]))
                    adjList[i].push_back(j);
    }

    // Tells you about the cards which can be played out of your hand
    vector<int> getPlayable(int topIdx, const vector<int>& handIndices) const {
        vector<int> result;

        for (int hi : handIndices)
            for (int neighbor : adjList[topIdx])
                if (neighbor == hi) {
                    result.push_back(hi);
                    break;
                }
        return result;
    }
};

// Deck Builder(Creating all 100 Cards)

vector<Card> buildDeck() {
    vector<Card> deck;
    Color colors[] = { RED, GREEN, BLUE, YELLOW };

    for (Color c : colors) {

        // Number cards: one 0, two each of 1-9
        deck.push_back({ c, NUMBER, 0 });
        for (int n = 1; n <= 9; ++n) {
            deck.push_back({ c, NUMBER, n });
            deck.push_back({ c, NUMBER, n });
        }

        // Action cards: 2 of each per color
        for (int i = 0; i < 2; ++i) {
            deck.push_back({ c, SKIP,     -1 });
            deck.push_back({ c, REVERSE,  -1 });
            deck.push_back({ c, DRAW_TWO, -1 });
        }
    }
    return deck; 
}

// Fisher-Yates shuffle using rand() function from <cstdlab>

void shuffleDeck(vector<Card> & deck) {
    for (int i = (int)deck.size() - 1; i > 0; --i) {
        int j = rand() % (i + 1); // generate a randon number
        swap(deck[i], deck[j]);   // swaps it with that nubmer
    }
}

// Game Piles(Main pile, discard pile, player pile, system pile)

struct GameState {
    stack<Card>  drawPile;    // Face down
    stack<Card>  discardPile; // Face up
    vector<Card> playerHand;  
    vector<Card> computerHand;
    bool  playerTurn;        
    bool  direction;         
    int   pendingDraw;       
    bool  saidUno; 
    vector<Card> allCards; // flat list of all 100 cards (index = node in graph)
    CardGraph    graph;    // playability graph built from allCards           

    // This metod will return the top card of the discard pile 

    Card topCard() const { 
        return discardPile.top(); 
    }
};


// visuals(prints a horizaontal line of 60 equal signs)

void printSeparator() {
    cout << "\n" << string(60, '=') << "\n";
}

// This method displays the all cards available with the player(not system)
// Along with their index 

void printHand(const vector<Card>& hand, bool showIndex = false) {
    for (int i = 0; i < (int)hand.size(); ++i) {
        if (showIndex) {
            cout << "  [" << i + 1 << "] ";
        }
        else {         
            cout << "  ";
        }
        cout << hand[i].display() << "\n";
    }
}

// Move top of discardPile back to drawPile when draw pile runs out of cards
// Not needed in 2 players

void reshuffleIfNeeded(GameState& gs) {
    
    // if draw piles has cards left
    if (!gs.drawPile.empty()){
        return;
    }

    // if the deck has less cards
    if (gs.discardPile.size() <= 1) {
        cout << "\n!! Both piles empty – cannot draw. Skipping draw.\n";
        return;
    }

    // store the top of the discard pile for game
    Card top = gs.discardPile.top();
    gs.discardPile.pop();

    // Collect all but the top discard and shuffle
    vector<Card> temp;
    while (!gs.discardPile.empty()) {
        temp.push_back(gs.discardPile.top());
        gs.discardPile.pop();
    }
    shuffleDeck(temp);
    for (Card& c : temp) gs.drawPile.push(c);
    gs.discardPile.push(top);

    cout << "\n[Deck reshuffled from discard pile]\n";
}

// Method that Takes the top card from the draw pile and gives it to the player

Card drawCard(GameState& gs) {

    reshuffleIfNeeded(gs);

    // if draw pile is empty
    if (gs.drawPile.empty()) {
        return { RED, NUMBER, 0 }; // dummy card
    }

    Card c = gs.drawPile.top();
    gs.drawPile.pop();
    return c;
}

// Method that Pushes the card into the discard pile

void playCard(GameState& gs, Card c) {
    gs.discardPile.push(c);
}

// Find the index of a card in the allCards flat list
// Matches by color + type + number
int findCardIndex(const vector<Card>& allCards, const Card& c) {
    for (int i = 0; i < (int)allCards.size(); ++i)
        if (allCards[i].color == c.color &&
            allCards[i].type  == c.type  &&
            allCards[i].number == c.number)
            return i;
            
    return -1; // not found
}

// Display Method(it displays the main menu)

void printStatus(const GameState& gs) {
    printSeparator();

    cout << BOLD << "  DISCARD TOP : " << RESET << gs.topCard().display() << "\n";
    cout << "  DRAW PILE   : " << gs.drawPile.size() << " cards remaining\n";

    if (gs.pendingDraw > 0)
        cout << "  !! Pending Draw: " << gs.pendingDraw << " cards\n";

    cout << "\n  COMPUTER    : " << gs.computerHand.size() << " card(s)\n";
    cout << "\n  YOUR HAND   :\n";
    printHand(gs.playerHand, true);

    printSeparator();
}

// Method to Check the UNO Call

void checkUnoCall(GameState& gs) {
    
    if (gs.playerHand.size() == 1 && !gs.saidUno) {
        cout << "\n  You forgot to say UNO! Penalty: draw 2 cards.\n";
        gs.playerHand.push_back(drawCard(gs));
        gs.playerHand.push_back(drawCard(gs));
    }
    gs.saidUno = false; 
}

// 1. Player's Turn

// Returns true if the game is over after this turn
bool playerTurn(GameState& gs) {
    printStatus(gs);

    // Handle pending Draw-2 stack
    if (gs.pendingDraw > 0) {
        // Player can stack another Draw-2 OR must take the penalty
        bool canStack = false;
        for (int i = 0; i < (int)gs.playerHand.size(); ++i) {
            if (gs.playerHand[i].type == DRAW_TWO) {
                canStack = true;
                break;
            }
        }

        // canStack = True means the player has Draw 2 card
        if (canStack) {
            cout << "\n  There are " << gs.pendingDraw
                 << " pending draw cards.\n"
                 << "  You have a Draw 2! Stack it? (y/n): ";

            char ch; 
            cin >> ch;

            if (ch == 'y' || ch == 'Y') {
                // Pick which Draw 2 to play
                cout << "  Choose your Draw 2 card index: ";

                // Show only Draw 2 cards
                for (int i = 0; i < (int)gs.playerHand.size(); ++i) {
                    if (gs.playerHand[i].type == DRAW_TWO)
                        cout << "    [" << i+1 << "] " << gs.playerHand[i].display() << "\n";
                }

                int choice; 
                cin >> choice; 
                choice--;
                
                // validate the choice
                if (choice >= 0 && choice < (int)gs.playerHand.size() &&
                    gs.playerHand[choice].type == DRAW_TWO)
                {
                    Card played = gs.playerHand[choice];
                    gs.playerHand.erase(gs.playerHand.begin() + choice);
                    playCard(gs, played);
                    gs.pendingDraw += 2;
                    cout << "  You stacked! Computer now must draw " << gs.pendingDraw << ".\n";
                    if (gs.playerHand.empty()) return true;
                    return false; 
                }
            }
        }

        // Take the penalty(not draw 2 cards present)
        cout << "\n  You must draw " << gs.pendingDraw << " card(s) and skip your turn!\n";
        for (int i = 0; i < gs.pendingDraw; ++i) {
            Card c = drawCard(gs);
            cout << "  Drew: " << c.display() << "\n";
            gs.playerHand.push_back(c);
        }
        gs.pendingDraw = 0;
        return false;
    }

    // Normal turn
    cout << "\n  Enter card number to play, 'd' to draw, or 'u' before playing for UNO: ";
    string input; 
    cin >> input;

    if (input == "u" || input == "U") {
        gs.saidUno = true;
        cout << "  UNO declared!\n  Now enter card number to play or 'd' to draw: ";
        cin >> input;
    }

    if (input == "d" || input == "D") {
        Card drawn = drawCard(gs);
        cout << "  You drew: " << drawn.display() << "\n";

        if (drawn.canPlayOn(gs.topCard())) {
            cout << "  Play it? (y/n): ";
            char ch;
            cin >> ch;

            if (ch == 'y' || ch == 'Y') {
                if (gs.playerHand.size() == 0) { 
                    playCard(gs, drawn);
                    return true;
                }
                playCard(gs, drawn);
                cout << "  Played: " << drawn.display() << "\n";

                // Handle action
                if (drawn.type == SKIP) {
                    cout << "  Computer's turn is SKIPPED!\n";
                    
                }
                else if (drawn.type == REVERSE) {
                    cout << "  REVERSE! (acts as Skip in 2-player — Computer is skipped)\n";
                }
                else if (drawn.type == DRAW_TWO) {
                    gs.pendingDraw += 2;
                    cout << "  Computer must draw " << gs.pendingDraw << " cards!\n";
                }
                // Mark that computer should be skipped if Skip/Reverse
                if (drawn.type == SKIP || drawn.type == REVERSE) {
                    gs.playerTurn = true; // stays player's turn (skip effect)
                } else {
                    gs.playerTurn = false; // give system turn
                }

                checkUnoCall(gs);

                if (gs.playerHand.empty()) return true;
                return false;
            } else {
                gs.playerHand.push_back(drawn);
                cout << "  Card kept. Turn ends.\n";
                return false;
            }
        } else {
            gs.playerHand.push_back(drawn);
            cout << "  Cannot play it. Turn ends.\n";
            return false;
        }
    }

    // Play a card by number
    int choice = -1;
    try { choice = stoi(input) - 1; } catch (...) { choice = -1; }

    if (choice < 0 || choice >= (int)gs.playerHand.size()) {
        cout << "  Invalid choice. Turn skipped.\n";
        return false;
    }

    // if the user plays the wrong card
    Card& chosen = gs.playerHand[choice];
    if (!chosen.canPlayOn(gs.topCard())) {
        cout << "  That card cannot be played on " << gs.topCard().display() << ". Try again.\n";
        gs.playerTurn = true; // stay on player
        return playerTurn(gs); // recurse once for retry
    }

    // correct card played
    Card played = chosen;
    gs.playerHand.erase(gs.playerHand.begin() + choice);
    playCard(gs, played);
    cout << "  You played: " << played.display() << "\n";

    if (played.type == SKIP) {
        cout << "  Computer's turn is SKIPPED!\n";
        gs.playerTurn = true;
    } 
    else if (played.type == REVERSE) {
        cout << "  REVERSE! Acts as Skip -- Computer loses its turn.\n";
        gs.playerTurn = true;
    } 
    else if (played.type == DRAW_TWO) {
        gs.pendingDraw += 2;
        cout << "  Computer must draw " << gs.pendingDraw << "!\n";
        gs.playerTurn = false;
    } 
    else {
        gs.playerTurn = false;
    }

    checkUnoCall(gs);
    if (gs.playerHand.empty()) return true;
    return false;
}

// System's Logic

bool computerTurn(GameState& gs) {
    cout << "\n  --- COMPUTER'S TURN ---\n";

    // Handle pending Draw-2 stack
    if (gs.pendingDraw > 0) {
        // Check if computer can stack
        int stackIdx = -1;
        for (int i = 0; i < (int)gs.computerHand.size(); ++i) {
            if (gs.computerHand[i].type == DRAW_TWO) {
                stackIdx = i;
                break;
            }
        }

        if (stackIdx != -1) {
            // Computer always stacks if it can
            Card played = gs.computerHand[stackIdx];
            gs.computerHand.erase(gs.computerHand.begin() + stackIdx);
            playCard(gs, played);
            gs.pendingDraw += 2;
            cout << "  Computer stacked a Draw 2! You must now draw " << gs.pendingDraw << " cards!\n";
            if (gs.computerHand.empty()) return true;
            gs.playerTurn = true;
            return false;
        }

        // Take penalty if it has not draw 2 card
        cout << "  Computer draws " << gs.pendingDraw << " card(s) and skips its turn.\n";
        for (int i = 0; i < gs.pendingDraw; ++i) {
            gs.computerHand.push_back(drawCard(gs));
        }
        gs.pendingDraw = 0;
        gs.playerTurn = true;
        return false;
    }

    // Find a playable card (prefer action cards, then number matches)
    int bestIdx = -1;

    // Priority 1: Draw Two
    for (int i = 0; i < (int)gs.computerHand.size(); ++i) {
        if (gs.computerHand[i].type == DRAW_TWO && gs.computerHand[i].canPlayOn(gs.topCard())) {
            bestIdx = i; 
            break;
        }
    }
    // Priority 2: Skip / Reverse
    if (bestIdx == -1) {
        for (int i = 0; i < (int)gs.computerHand.size(); ++i) {
            if ((gs.computerHand[i].type == SKIP || gs.computerHand[i].type == REVERSE)
                && gs.computerHand[i].canPlayOn(gs.topCard())) {
                bestIdx = i; 
                break;
            }
        }
    }
    // Priority 3: Any playable card
    // if (bestIdx == -1) {
    //     for (int i = 0; i < (int)gs.computerHand.size(); ++i) {
    //         if (gs.computerHand[i].canPlayOn(gs.topCard())) {
    //             bestIdx = i; 
    //             break;
    //         }
    //     }
    // }

    // Priority 3: Any playable card — use the graph
    if (bestIdx == -1) {
        int topIdx = findCardIndex(gs.allCards, gs.topCard());
        if (topIdx != -1) {
            // Build hand indices list
            vector<int> handIndices;
            for (int i = 0; i < (int)gs.computerHand.size(); ++i) {
                int idx = findCardIndex(gs.allCards, gs.computerHand[i]);
                if (idx != -1) 
                     handIndices.push_back(idx);
            }

            // Query graph for playable cards
            vector<int> playable = gs.graph.getPlayable(topIdx, handIndices);
            if (!playable.empty()) {
                // Map graph index back to hand index
                for (int i = 0; i < (int)gs.computerHand.size(); ++i) {
                    int idx = findCardIndex(gs.allCards, gs.computerHand[i]);
                    if (idx == playable[0]) { bestIdx = i; break; }
                }
            }
        }
    }

    if (bestIdx == -1) {
        // Draw a card
        Card drawn = drawCard(gs);
        cout << "  Computer draws a card.\n";

        if (drawn.canPlayOn(gs.topCard())) {
            cout << "  Computer plays drawn card: " << drawn.display() << "\n";
            playCard(gs, drawn);

            // Handle action
            if (drawn.type == SKIP || drawn.type == REVERSE) {
                cout << "  Your turn is SKIPPED!\n";
                gs.playerTurn = false; // stays computer
            } 
            else if (drawn.type == DRAW_TWO) {
                gs.pendingDraw += 2;
                cout << "  You must draw " << gs.pendingDraw << " cards!\n";
                gs.playerTurn = true;
            } 
            else {
                gs.playerTurn = true;
            }

            if (gs.computerHand.empty()) return true;
            return false;
        } 
        else {
            gs.computerHand.push_back(drawn);
            cout << "  Computer cannot play. Turn ends.\n";
            gs.playerTurn = true;
            return false;
        }
    }

    Card played = gs.computerHand[bestIdx];
    gs.computerHand.erase(gs.computerHand.begin() + bestIdx);
    playCard(gs, played);
    cout << "  Computer plays: " << played.display() << "\n";

    if (gs.computerHand.size() == 1)
        cout << "  Computer says: " << BOLD << "UNO!" << RESET << "\n";

    if (played.type == SKIP || played.type == REVERSE) {
        cout << "  Your turn is SKIPPED!\n";
        gs.playerTurn = false; // computer goes again
    } 
    else if (played.type == DRAW_TWO) {
        gs.pendingDraw += 2;
        cout << "  You must draw " << gs.pendingDraw << " cards!\n";
        gs.playerTurn = true;
    } 
    else {
        gs.playerTurn = true;
    }

    if (gs.computerHand.empty()) return true;
    return false;
}

// Game Setup(initial setup, beginning of the game)

GameState setupGame() {
    GameState gs;
    gs.playerTurn  = true;
    gs.direction   = true;
    gs.pendingDraw = 0;
    gs.saidUno     = false;

    vector<Card> deck = buildDeck();
    shuffleDeck(deck);

    // Build card playability graph
    gs.allCards = deck;          // store flat card list
    gs.graph.build(gs.allCards); // build adjacency list

    // Push all cards onto draw pile
    for (Card& c : deck) gs.drawPile.push(c);

    // Deal 7 to player
    for (int i = 0; i < 7; ++i) {
        gs.playerHand.push_back(drawCard(gs));
    }
    // Deal 7 to computer
    for (int i = 0; i < 7; ++i) {
        gs.computerHand.push_back(drawCard(gs));
    }

    // Flip top card to start discard pile
    Card startCard = drawCard(gs);
    gs.discardPile.push(startCard);

    cout << "\n  Starting card flipped: " << startCard.display() << "\n";

    // Apply starting card effects
    if (startCard.type == SKIP) {
        cout << "  Starting card is Skip -- Player's first turn is SKIPPED!\n";
        gs.playerTurn = false;
    } 
    else if (startCard.type == REVERSE) {
        cout << "  Starting card is Reverse -- Acts as Skip in 2-player. Player's turn is SKIPPED!\n";
        gs.playerTurn = false;
    } 
    else if (startCard.type == DRAW_TWO) {
        cout << "  Starting card is Draw Two -- Player must draw 2 and turn is skipped!\n";
        gs.pendingDraw = 2;
        gs.playerTurn  = true; // player faces the penalty
    }

    return gs;
}

// Main Method

int main() {
    // every game gets a diff shuffle
    srand((unsigned)time(nullptr));

    cout << "\n" << string(60, '#') << "\n";

    cout << "#" << string(22, ' ') << BOLD << "  UNO GAME  " << RESET
         << string(22, ' ') << "#\n";
    cout << string(60, '#') << "\n";
    cout << "\n  Rules:\n"
         << "   - Match top card by color, number, or action type.\n"
         << "   - 'd'  : draw a card\n"
         << "   - 'u'  : say UNO (before playing your second-to-last card)\n"
         << "   - Enter the card number (1, 2, . . .) to play it.\n"
         << "   - Draw 2 can be stacked!\n\n";

    GameState gs = setupGame();

    bool gameOver = false;
    
    // Deciding the Winner
    while (!gameOver) {
        if (gs.playerTurn) {
            gameOver = playerTurn(gs);
            if (gameOver) {
                printSeparator();
                cout << BOLD << "\n  *** YOU WIN! Congratulations! ***\n" << RESET;
                cout << "  Computer has " << gs.computerHand.size() << " card(s) left.\n";
                break;
            }
        } 
        else {
            gameOver = computerTurn(gs);
            if (gameOver) {
                printSeparator();
                cout << BOLD << "\n  *** COMPUTER WINS! Better luck next time. ***\n" << RESET;
                cout << "  You had " << gs.playerHand.size() << " card(s) left.\n";
                break;
            }
        }
    }

    printSeparator();
    cout << "\n  Thanks for playing UNO!\n\n";
    return 0;
}