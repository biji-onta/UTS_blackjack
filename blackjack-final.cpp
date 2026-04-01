/*
 * ============================================================
 *  BLACKJACK + PLAYER MANAGEMENT SYSTEM in C++
 *
 *  C++ Concepts Used:
 *    - struct       : Card, HandNode, Hand, PlayerProfile
 *    - array        : 52-card deck
 *    - pointer      : dealCard(), linked list traversal
 *    - linked list  : player registry (CRUD) + card hand
 *
 *  CRUD Operations:
 *    - CREATE  : Add new player profile
 *    - READ    : Show all players / leaderboard
 *    - UPDATE  : Edit player name or chips
 *    - DELETE  : Remove a player profile
 * ============================================================
 */

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>
using namespace std;

// ═══════════════════════════════════════════════════════
//  SECTION 1 — CARD & HAND (struct + linked list)
// ═══════════════════════════════════════════════════════

struct Card {
    string suit;
    string rank;
    int    value;
};

struct HandNode {
    Card      card;
    HandNode* next;
    HandNode(Card c) : card(c), next(nullptr) {}
};

struct Hand {
    HandNode* head;
    int       size;

    Hand() : head(nullptr), size(0) {}

    void addCard(Card c) {
        HandNode* node = new HandNode(c);
        if (!head) { head = node; return; }
        HandNode* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
        size++;
    }

    int total() const {
        int sum = 0, aces = 0;
        HandNode* cur = head;
        while (cur) {
            sum += cur->card.value;
            if (cur->card.rank == "A") aces++;
            cur = cur->next;
        }
        while (sum > 21 && aces > 0) { sum -= 10; aces--; }
        return sum;
    }

    void clear() {
        HandNode* cur = head;
        while (cur) { HandNode* t = cur; cur = cur->next; delete t; }
        head = nullptr; size = 0;
    }

    void print(bool hideFirst = false) const {
        HandNode* cur = head;
        int i = 0;
        while (cur) {
            if (hideFirst && i == 0) cout << " [???]";
            else cout << " [" << cur->card.rank << " " << cur->card.suit[0] << "]";
            cur = cur->next; i++;
        }
        cout << "\n";
    }
};

// ═══════════════════════════════════════════════════════
//  SECTION 2 — PLAYER REGISTRY (linked list CRUD)
// ═══════════════════════════════════════════════════════

struct PlayerProfile {
    int            id;
    string         name;
    int            chips;
    int            wins;
    int            losses;
    PlayerProfile* next;   // pointer to next profile in list

    PlayerProfile(int i, string n, int c)
        : id(i), name(n), chips(c), wins(0), losses(0), next(nullptr) {}
};

// ── Registry: singly linked list of PlayerProfile ──
struct PlayerRegistry {
    PlayerProfile* head;
    int            nextId;

    PlayerRegistry() : head(nullptr), nextId(1) {}

    // ── CREATE ──────────────────────────────────────────
    void addPlayer(string name, int startChips = 100, bool silent = false) {
        PlayerProfile* node = new PlayerProfile(nextId++, name, startChips);
        if (!head) { head = node; }
        else {
            PlayerProfile* cur = head;
            while (cur->next) cur = cur->next;
            cur->next = node;
        }
        if (!silent)
            cout << "\n  [+] Player \"" << name << "\" added (ID: " << node->id << ").\n";
    }

    // ── READ (find by id) ────────────────────────────────
    PlayerProfile* findById(int id) {
        PlayerProfile* cur = head;
        while (cur) {
            if (cur->id == id) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    // ── READ (show all) ──────────────────────────────────
    void showAll() const {
        if (!head) { cout << "\n  No players registered yet.\n"; return; }

        cout << "\n";
        cout << "  +---------+----------------------+--------+------+--------+\n";
        cout << "  | ID      | Name                 | Chips  | Wins | Losses |\n";
        cout << "  +---------+----------------------+--------+------+--------+\n";

        PlayerProfile* cur = head;
        while (cur) {
            cout << "  | "
                 << left  << setw(7)  << cur->id    << " | "
                 << left  << setw(20) << cur->name  << " | "
                 << right << setw(6)  << cur->chips << " | "
                 << right << setw(4)  << cur->wins  << " | "
                 << right << setw(6)  << cur->losses << " |\n";
            cur = cur->next;
        }
        cout << "  +---------+----------------------+--------+------+--------+\n";
    }

    // ── UPDATE ──────────────────────────────────────────
    void updatePlayer(int id) {
        PlayerProfile* p = findById(id);
        if (!p) { cout << "\n  Player ID " << id << " not found.\n"; return; }

        cout << "\n  Editing: \"" << p->name << "\" | Chips: " << p->chips << "\n";
        cout << "  1. Change name\n";
        cout << "  2. Change chips\n";
        cout << "  3. Change both\n";
        cout << "  Choice: ";
        int choice; cin >> choice;

        if (choice == 1 || choice == 3) {
            cout << "  New name: ";
            cin  >> p->name;
        }
        if (choice == 2 || choice == 3) {
            cout << "  New chips amount: ";
            cin  >> p->chips;
            if (p->chips < 0) p->chips = 0;
        }
        cout << "  [*] Player updated successfully.\n";
    }

    // ── DELETE ──────────────────────────────────────────
    void deletePlayer(int id) {
        if (!head) { cout << "\n  No players to delete.\n"; return; }

        if (head->id == id) {
            PlayerProfile* temp = head;
            head = head->next;
            cout << "\n  [-] Player \"" << temp->name << "\" deleted.\n";
            delete temp;
            return;
        }

        PlayerProfile* prev = head;
        while (prev->next && prev->next->id != id)
            prev = prev->next;

        if (!prev->next) { cout << "\n  Player ID " << id << " not found.\n"; return; }

        PlayerProfile* target = prev->next;
        prev->next = target->next;
        cout << "\n  [-] Player \"" << target->name << "\" deleted.\n";
        delete target;
    }

    void clear() {
        PlayerProfile* cur = head;
        while (cur) { PlayerProfile* t = cur; cur = cur->next; delete t; }
        head = nullptr;
    }
};

// ═══════════════════════════════════════════════════════
//  SECTION 3 — DECK (array + pointer)
// ═══════════════════════════════════════════════════════

const int DECK_SIZE = 52;
Card deck[DECK_SIZE];   // ARRAY of 52 Card structs
int  deckIndex = 0;

void buildDeck() {
    string suits[]  = {"Hearts","Diamonds","Clubs","Spades"};
    string ranks[]  = {"2","3","4","5","6","7","8","9","10","J","Q","K","A"};
    int    values[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};
    int i = 0;
    for (int s = 0; s < 4; s++)
        for (int r = 0; r < 13; r++) {
            deck[i] = {suits[s], ranks[r], values[r]};
            i++;
        }
}

void shuffleDeck() {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card tmp = deck[i]; deck[i] = deck[j]; deck[j] = tmp;
    }
    deckIndex = 0;
}

// Returns a POINTER to the next card in the deck array
Card* dealCard() {
    if (deckIndex >= DECK_SIZE) { shuffleDeck(); cout << "  [Deck reshuffled]\n"; }
    return &deck[deckIndex++];
}

// ═══════════════════════════════════════════════════════
//  SECTION 4 — BLACKJACK GAME ROUND
// ═══════════════════════════════════════════════════════

void printLine() {
    cout << "  ----------------------------------------\n";
}

void playBlackjack(PlayerProfile* p) {
    Hand playerHand, dealerHand;
    int  bet = 0;

    cout << "\n  Playing as: " << p->name
         << "  |  Chips: " << p->chips << "\n";

    // ── PLACE BET ──
    do {
        cout << "  Your bet (1-" << p->chips << ", 0 = back to menu): ";
        cin  >> bet;
        if (bet == 0) { playerHand.clear(); dealerHand.clear(); return; }
    } while (bet < 1 || bet > p->chips);

    p->chips -= bet;

    // ── DEAL ──
    playerHand.addCard(*dealCard());
    dealerHand.addCard(*dealCard());
    playerHand.addCard(*dealCard());
    dealerHand.addCard(*dealCard());

    // ── SHOW TABLE ──
    auto showTable = [&](bool hideDealer) {
        printLine();
        cout << "  DEALER : ";
        dealerHand.print(hideDealer);
        if (!hideDealer)
            cout << "  Total  : " << dealerHand.total() << "\n";
        cout << "\n";
        cout << "  YOU    : ";
        playerHand.print();
        cout << "  Total  : " << playerHand.total() << "\n";
        printLine();
    };

    showTable(true);

    bool bust      = false;
    bool blackjack = (playerHand.total() == 21);

    // ── PLAYER TURN ──
    if (!blackjack) {
        char ch;
        do {
            cout << "  (H)it  /  (S)tand: ";
            cin  >> ch;
            if (ch == 'H' || ch == 'h') {
                playerHand.addCard(*dealCard());
                showTable(true);
                if (playerHand.total() > 21) {
                    cout << "  BUST! Over 21.\n";
                    bust = true;
                    break;
                }
            }
        } while (ch != 'S' && ch != 's' && !bust);
    }

    // ── DEALER TURN ──
    if (!bust) {
        cout << "\n  -- Dealer reveals --\n";
        showTable(false);
        while (dealerHand.total() < 17) {
            cout << "  Dealer hits...\n";
            dealerHand.addCard(*dealCard());
            showTable(false);
        }
    }

    // ── RESULT ──
    int pt = playerHand.total();
    int dt = dealerHand.total();
    printLine();
    cout << "  Result: You=" << pt << "  Dealer=" << dt << "\n\n";

    if (bust) {
        cout << "  LOSE — you busted.\n";
        p->losses++;
    } else if (blackjack && dt != 21) {
        int pay = bet + bet * 3 / 2;
        cout << "  BLACKJACK! You win " << pay << " chips (3:2)!\n";
        p->chips += pay;
        p->wins++;
    } else if (dt > 21 || pt > dt) {
        cout << "  WIN! You gain " << bet * 2 << " chips.\n";
        p->chips += bet * 2;
        p->wins++;
    } else if (pt == dt) {
        cout << "  PUSH — bet returned.\n";
        p->chips += bet;
    } else {
        cout << "  LOSE — dealer wins.\n";
        p->losses++;
    }

    cout << "\n  Chips remaining: " << p->chips << "\n";
    printLine();

    playerHand.clear();
    dealerHand.clear();

    if (deckIndex > DECK_SIZE * 3 / 4) shuffleDeck();
}

// ═══════════════════════════════════════════════════════
//  SECTION 5 — MENUS
// ═══════════════════════════════════════════════════════

void playerManagementMenu(PlayerRegistry& reg) {
    int choice;
    do {
        cout << "\n  ======= PLAYER MANAGEMENT =============\n";
        cout << "  1. Show all players    (READ)\n";
        cout << "  2. Add new player      (CREATE)\n";
        cout << "  3. Edit a player       (UPDATE)\n";
        cout << "  4. Delete a player     (DELETE)\n";
        cout << "  0. Back to main menu\n";
        cout << "  > ";
        cin  >> choice;
        cout << "\n";

        switch (choice) {

            case 1: // READ
                reg.showAll();
                break;

            case 2: { // CREATE
                string name;
                int chips;
                cout << "  Player name  : "; cin >> name;
                cout << "  Starting chips (enter 0 for default 100): "; cin >> chips;
                if (chips <= 0) chips = 100;
                reg.addPlayer(name, chips);
                break;
            }

            case 3: { // UPDATE
                reg.showAll();
                if (!reg.head) break;
                int id;
                cout << "  Enter Player ID to edit: "; cin >> id;
                reg.updatePlayer(id);
                break;
            }

            case 4: { // DELETE
                reg.showAll();
                if (!reg.head) break;
                int id;
                cout << "  Enter Player ID to delete: "; cin >> id;
                cout << "  Confirm delete? (y/n): ";
                char c; cin >> c;
                if (c == 'y' || c == 'Y') reg.deletePlayer(id);
                else cout << "  Cancelled.\n";
                break;
            }

            case 0:
                break;

            default:
                cout << "  Invalid option.\n";
        }

    } while (choice != 0);
}

void playGameMenu(PlayerRegistry& reg) {
    if (!reg.head) {
        cout << "\n  No players found. Add a player first.\n";
        return;
    }

    reg.showAll();
    int id;
    cout << "\n  Enter Player ID: ";
    cin  >> id;

    PlayerProfile* p = reg.findById(id);
    if (!p) { cout << "  Player not found.\n"; return; }
    if (p->chips <= 0) {
        cout << "  " << p->name << " has no chips. Edit player to add chips.\n";
        return;
    }

    char again = 'y';
    while ((again == 'y' || again == 'Y') && p->chips > 0) {
        playBlackjack(p);
        if (p->chips > 0) {
            cout << "  Play again? (y/n): ";
            cin  >> again;
        } else {
            cout << "  Out of chips! Go to Player Management to add more.\n";
        }
    }
}

// ═══════════════════════════════════════════════════════
//  MAIN
// ═══════════════════════════════════════════════════════

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    buildDeck();
    shuffleDeck();

    PlayerRegistry registry;

    // Seed 3 default players (silent = no print)
    registry.addPlayer("Alice", 200, true);
    registry.addPlayer("Bob",   150, true);
    registry.addPlayer("Carol", 100, true);

    cout << "\n";
    cout << "  ██████╗ ██╗      █████╗  ██████╗██╗  ██╗     ██╗ █████╗  ██████╗██╗  ██╗\n";
    cout << "  ██╔══██╗██║     ██╔══██╗██╔════╝██║ ██╔╝     ██║██╔══██╗██╔════╝██║ ██╔╝\n";
    cout << "  ██████╔╝██║     ███████║██║     █████╔╝      ██║███████║██║     █████╔╝ \n";
    cout << "  ██╔══██╗██║     ██╔══██║██║     ██╔═██╗ ██   ██║██╔══██║██║     ██╔═██╗ \n";
    cout << "  ██████╔╝███████╗██║  ██║╚██████╗██║  ██╗╚█████╔╝██║  ██║╚██████╗██║  ██╗\n";
    cout << "  ╚═════╝ ╚══════╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝ ╚════╝ ╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝\n";
    cout << "\n  Welcome to Blackjack! Try to beat the dealer without going over 21.\n";

    int choice;
    do {
        cout << "\n  ======= MAIN MENU ======================\n";
        cout << "  1. Player Management (CRUD)\n";
        cout << "  2. Play Blackjack\n";
        cout << "  0. Exit\n";
        cout << "  > ";
        cin  >> choice;

        if      (choice == 1) playerManagementMenu(registry);
        else if (choice == 2) playGameMenu(registry);
        else if (choice != 0) cout << "  Invalid option.\n";

    } while (choice != 0);

    cout << "\n  Goodbye! Thanks for playing.\n\n";
    registry.clear();
    return 0;
}
