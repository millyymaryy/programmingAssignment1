#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <random>

using namespace std;

static const int MAX_SPACES = 40;

// -------------------------------
// Data class (NOT a struct)
// -------------------------------
class MonopolySpace {
public:
string propertyName;
string propertyColor;
int value;
int rent;

    MonopolySpace() {
        propertyName = "";
        propertyColor = "";
        value = 0;
        rent = 0;
    }

    MonopolySpace(string propertyName, string propertyColor, int value, int rent) {
        /* TODO: Define overloaded constructor here */
        this->propertyName = propertyName;
        this->propertyColor = propertyColor;
        this->value = value;
        this->rent = rent;
    }
    void print() {
        cout << propertyName << " | ";
        cout << propertyColor << " | $" << value << " | Rent " << rent;
        cout << endl;
    }
    void setPropertyName(string propertyName) {
        this->propertyName = propertyName;
    }
    string getName() {
        return propertyName;
    }

    void setPropertyColor(string color) {
        this->propertyColor = color;
    }
    string getColor() {
        return propertyColor;
    }

    void setValue(int value) {
        this->value = value;
    }
    int getValue() {
        return value;
    }

    void setRent(int rent) {
        this->rent = rent;
    }

    int getRent() {
        return rent;
    }
    //make setter function?
    bool isEqual(MonopolySpace other) {
        /* TODO: Define isEqual here (compare by name is fine if you enforce uniqueness) */
        if(propertyName == other.getName()){
            return true;
        }
        return false;

    }

};

// -------------------------------
// Template Node class (NOT a struct)
// -------------------------------
template <typename T>
class Node {
public:
    T data;
    Node<T>* nextNode;

    Node(T value) { //the node depends on the value
        data = value;
        nextNode = nullptr;
    }
    void print(){
        data.print();
    }
};

    // -------------------------------
    // Template Circular Linked List class
    // Spring 2026 version: traversable board
    // -------------------------------
    template <typename T>
    class CircularLinkedList {
    private:
        Node<T>* headNode;
        Node<T>* tailNode;

        // player cursor for traversal-based gameplay
        Node<T>* playerNode;

        int nodeCount;
        int passGoCount;

    public:
        CircularLinkedList() {
            headNode = nullptr;
            tailNode = nullptr;
            playerNode = nullptr;

            nodeCount = 0;
            passGoCount = 0;
        }

        void setPassGoCount(int count) {
            this->passGoCount = count;
        }
        int getPassGoCount() {
            return passGoCount;
        }

        // -------------------------------
        // Board Construction Policy (Reminder)
        // -------------------------------
        // Spaces are added during board construction BEFORE gameplay.
        // You choose how to construct the board:
        // - hardcode spaces, read from file, or generate programmatically
        // The only non-negotiable requirement:
        // - enforce MAX_SPACES
        // - maintain circular integrity
        // -------------------------------

        // -------------------------------
        // Core A: Add a Space with Capacity Enforcement
        // -------------------------------
        // TODO:
        // - If nodeCount == MAX_SPACES return false (do not corrupt list)
        // - Create new node
        // - If empty list: head=tail=player=new, new->next=head
        // - Else: tail->next=new, tail=new, tail->next=head
        // - nodeCount++

        bool addSpace(T value) {
            if(nodeCount == MAX_SPACES){ //prevents from adding more than 40
                return false;
            }
            Node<T>* newNode = new Node<T>(value); //creating node
            if(headNode == nullptr){ //if empty
                headNode = newNode;
                tailNode = newNode;
                playerNode = newNode;
                newNode->nextNode = headNode; //making it circle back
            }
            else { //if list is not empty then,
                tailNode->nextNode = newNode; //add a node to the tail
                tailNode = newNode; //make the tail equal the newNode
                tailNode->nextNode = headNode; //circle it back to the head
            }
            nodeCount++; // increase the count
            return true;
        }

        // -------------------------------
        // Core B: Add Multiple Spaces at Once
        // -------------------------------
        int addMany(vector<T> values) {
            // TODO:
            // - Add sequentially until full
            // - Stop exactly when you reach MAX_SPACES
            // - Return number successfully added
            // - Do not corrupt pointers if capacity is exceeded
            int add = 0; //startline
            for (int i=0;i<(int)values.size() && nodeCount < MAX_SPACES;i++) {
                if (addSpace(values[i])) {
                    add++;
                }
                else {
                    return add;
                }
            }
        }
        void printBoard() {
            Node<T>* temp = headNode;
            do {
                temp->print();
                temp = temp->nextNode;
            }while (temp!= headNode );
        }

        // -------------------------------
        // Core C: Traversal-Based Player Movement
        // -------------------------------
        void movePlayer(int steps) {
            // TODO:
            // - Move playerNode forward 'steps' times, node-by-node
            // - Wrap naturally because list is circular
            // - Detect and track passing GO:
            //   increment passGoCount when a move crosses from tail back to head
            // - Must handle empty list safely

            if (headNode == nullptr) {
                return;
            }
            playerNode = headNode;
            for (int i=0;i<steps;i++) {
                playerNode = playerNode->nextNode;

                if (playerNode->nextNode == headNode) {
                    passGoCount++;
                }
            }

        }

        // -------------------------------
        // Core D: Controlled Board Display
        // -------------------------------
        void printFromPlayer(int count) {
            // TODO:
            // - Print exactly 'count' nodes starting from playerNode
            // - Must not infinite loop
            // - Must handle empty list
            // - Output must be deterministic and readable
            if (headNode == nullptr) {
                return;
            }
            playerNode = headNode;
            for (int i = 0; i<count; i++) {
                playerNode = playerNode->nextNode;
                playerNode->print();
            }
        }

        // Optional helper: print full board once (one full cycle)
        void printBoardOnce() {
            // TODO:
            // - Traverse exactly one full cycle and print each node
            if (headNode == nullptr) {
                return;
            }
            playerNode = headNode;
            do {
                playerNode->print();
            }
            while (playerNode->nextNode != headNode);
        }

        // -------------------------------
        // Advanced Option A (Level 1): removeByName
        // -------------------------------
        bool removeByName(string name) {
            // TODO:
            // - Delete FIRST matching node
            // - Must handle:
            //   - deleting head
            //   - deleting tail
            //   - deleting the only-node list
            // - Maintain circular link tail->next=head
            // - If playerNode points to deleted node, move playerNode to a safe node
            // - nodeCount--
            if (headNode == nullptr) {
                //empty list
                return false;
            }
            do {
                if (playerNode->nextNode->data.getName() == headNode->data.getName()){
                    tailNode = playerNode->nextNode;
                    if (headNode == playerNode) { //deleting headNode
                        Node<T>* temp = headNode;
                        headNode = headNode->nextNode;
                        delete temp;
                        nodeCount--;
                    }
                    else if (tailNode->data.getName() == headNode->data.getName()) {//deleting tail
                        Node<T>* temp = headNode;
                        delete tailNode;
                        tailNode = temp;
                        tailNode->nextNode = headNode;
                        nodeCount--;
                    }
                    else if ((headNode == nullptr)&& (tailNode == nullptr)) {//deleting the only node
                        delete playerNode;
                        headNode = nullptr;
                        tailNode = nullptr;
                        playerNode = nullptr;
                        nodeCount--;
                    }
                    else { //delete first matching node
                        if(playerNode->data.getName() == name){
                            delete playerNode;
                            nodeCount--;
                        }

                    }
                }

            }
            while (playerNode->data.getName() != name);
            return true;
        }



        // -------------------------------
        // Advanced Option A (Level 1): findByColor
        // -------------------------------
        vector<string> findByColor(string color){
            // TODO:
            // - Traverse ring exactly once (whole linkedlist by color)
            // - Collect matching names in vector<string> (print out)
            // - Return matches
            //  vector<string> nothing = "nothing";

            if (headNode == nullptr) {
                return vector<string>();
            }
            playerNode->data.getColor() = headNode->data.getColor();
            do {
                playerNode->data.print();
            }
            while (playerNode->nextNode->data.getColor() != headNode->data.getColor());

            if (playerNode->data.getColor() == color) {
                playerNode->print();
            }
            return vector<string>();
        }
        /*
                   // -------------------------------
                   // Advanced Option B (Level 2): Mirror the Board (Circular Reversal)
                   // -------------------------------
                   void mirrorBoard() {
                       // TODO:
                       // - Reverse the direction of the circular list by reversing next pointers
                       // - Preserve circular structure
                       // - Correctly handle empty list and single-node list
                       // - Player cursor must remain on the same logical space after reversal
                       cout << "mirrorBoard unwritten" << endl;
                   }
               */
        // -------------------------------
        // Edge-case helper: countSpaces O(n)
        // -------------------------------
        int countSpaces(){
            // TODO:
            // - Must be O(n), traverse exactly once with correct stop condition
            // - Do NOT rely on nodeCount for this method
            if (headNode == nullptr) {
                return 0;
            }
            playerNode = headNode;
            do {
                playerNode = playerNode->nextNode;
            }
            while (playerNode->nextNode != headNode);
        }

        // -------------------------------
        // Cleanup
        // -------------------------------
        // TODO:
        // - Safely delete all nodes
        // - Tip: if tailNode exists, break the cycle first: tailNode->nextNode = nullptr
        // - Then delete like a normal singly linked list
        void clear(){
            if  (headNode == nullptr) {
                return;
            }
            playerNode = headNode;
            tailNode->nextNode = nullptr;
            Node<T>* temp = headNode;
            do {
                temp->nextNode = playerNode->nextNode;
                playerNode = playerNode->nextNode;
                delete temp;
            }
            while (playerNode->nextNode != headNode);
        }
    };

        // -------------------------------
        // Main: playable loop demo
        // -------------------------------
        int rollDice2to12() {
            return (rand() % 6 + 1) + (rand() % 6 + 1);
        }

            int main() {
                srand(static_cast<unsigned>(time(nullptr)));

                CircularLinkedList<MonopolySpace> board;

                // -------------------------------
                // Board Construction Phase
                // -------------------------------
                // You decide how to build the board:
                // - hardcode spaces, load from file, or generate spaces programmatically
                // The only requirement: never exceed MAX_SPACES and keep the list circular.
                //
                // Example (hardcoded) usage:


                //
                // NOTE: This starter calls addSpace once to show the intended API,
                // but your final submission should build a meaningful board.
                // board.addSpace(MonopolySpace("GO", "None", 0, 0));

                // -------------------------------
                // Playable Traversal Loop
                // -------------------------------
                for (int turn = 1; turn <= 10; turn++) {
                    int roll = rollDice2to12();
                    cout << "\nTurn " << turn << " | Rolled: " << roll << endl;

                    board.movePlayer(roll);

                    cout << "Board view from player (next 5 spaces):" << endl;
                    board.printFromPlayer(5);

                    cout << "Times passed GO so far: " << board.getPassGoCount() << endl;
                }

                // -------------------------------
                // Advanced Feature Demos (students choose path)
                // -------------------------------
                // Option A examples:
                board.removeByName("Baltic Avenue");
                vector<string> brownProps = board.findByColor("Brown");
                //
                // Option B example:
                // board.mirrorBoard();
                //string propertyName = "Milly's Place";
                // string propertyColor = "Pink";
                // int value = 1000;
                //  int rent = 10;
                vector<MonopolySpace> spaces;
                spaces.push_back(MonopolySpace("GO","Clear",0,0));
                spaces.push_back(MonopolySpace("Milly's Place","Pink",1000,10));
                spaces.push_back(MonopolySpace("Manju's Place","Pink",500,3));
                spaces.push_back(MonopolySpace("Jackson's Place","Green",5,1));

                board.addMany(spaces);

                board.printBoard();

                return 0;
            }
