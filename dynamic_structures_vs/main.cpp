
#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

using std::cin;
using std::cout;
using std::endl;
using std::string;

void clearInput()
{
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            clearInput();
            return value;
        }
        cout << "Invalid input. Please enter an integer." << endl;
        clearInput();
    }
}

string readLine(const string& prompt)
{
    cout << prompt;
    string s;
    std::getline(cin, s);
    return s;
}

struct SNode
{
    int value;
    SNode* next;

    explicit SNode(int v) : value(v), next(nullptr) {}
};

struct DNode
{
    string data;
    DNode* prev;
    DNode* next;

    explicit DNode(const string& d) : data(d), prev(nullptr), next(nullptr) {}
};

class SinglyLinkedList
{
private:
    SNode* head;
    SNode* tail;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr) {}

    ~SinglyLinkedList()
    {
        clear();
    }

    bool empty() const
    {
        return head == nullptr;
    }

    void clear()
    {
        while (head != nullptr)
        {
            SNode* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
    }

    void createFromInput()
    {
        clear();
        int n = readInt("How many elements do you want to create? ");
        for (int i = 0; i < n; ++i)
        {
            int value = readInt("Enter value #" + std::to_string(i + 1) + ": ");
            addToEnd(value);
        }
        cout << "List created." << endl;
    }

    void show() const
    {
        if (empty())
        {
            cout << "List is empty." << endl;
            return;
        }

        cout << "List: ";
        SNode* temp = head;
        while (temp != nullptr)
        {
            cout << temp->value;
            if (temp->next != nullptr)
                cout << " -> ";
            temp = temp->next;
        }
        cout << endl;
    }

    void addToBegin(int value)
    {
        SNode* temp = new SNode(value);
        temp->next = head;
        head = temp;
        if (tail == nullptr)
            tail = temp;
    }

    void addToEnd(int value)
    {
        SNode* temp = new SNode(value);
        if (tail == nullptr)
        {
            head = tail = temp;
        }
        else
        {
            tail->next = temp;
            tail = temp;
        }
    }

    bool addAfterKey(int key, int value)
    {
        SNode* current = head;
        while (current != nullptr)
        {
            if (current->value == key)
            {
                SNode* temp = new SNode(value);
                temp->next = current->next;
                current->next = temp;
                if (tail == current)
                    tail = temp;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool removeFromBegin()
    {
        if (empty())
            return false;

        SNode* temp = head;
        head = head->next;
        delete temp;
        if (head == nullptr)
            tail = nullptr;
        return true;
    }

    bool removeFromEnd()
    {
        if (empty())
            return false;

        if (head == tail)
        {
            delete head;
            head = tail = nullptr;
            return true;
        }

        SNode* prev = head;
        while (prev->next != tail)
            prev = prev->next;

        delete tail;
        tail = prev;
        tail->next = nullptr;
        return true;
    }

    bool removeByKey(int key)
    {
        if (empty())
            return false;

        if (head->value == key)
            return removeFromBegin();

        SNode* prev = head;
        SNode* current = head->next;

        while (current != nullptr)
        {
            if (current->value == key)
            {
                prev->next = current->next;
                if (current == tail)
                    tail = prev;
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }
};

class DoublyLinkedList
{
private:
    DNode* head;
    DNode* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList()
    {
        clear();
    }

    void clear()
    {
        while (head != nullptr)
        {
            DNode* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
    }

    bool empty() const
    {
        return head == nullptr;
    }

    void createFromInput()
    {
        clear();
        int n = readInt("How many surnames do you want to enter? ");
        for (int i = 0; i < n; ++i)
        {
            string item = readLine("Enter surname #" + std::to_string(i + 1) + ": ");
            pushBack(item);
        }
        cout << "Doubly linked list created." << endl;
    }

    void pushBack(const string& value)
    {
        DNode* temp = new DNode(value);
        if (tail == nullptr)
        {
            head = tail = temp;
        }
        else
        {
            tail->next = temp;
            temp->prev = tail;
            tail = temp;
        }
    }

    void showFromBegin() const
    {
        if (empty())
        {
            cout << "List is empty." << endl;
            return;
        }

        cout << "From begin:" << endl;
        DNode* temp = head;
        while (temp != nullptr)
        {
            cout << "  " << temp->data << endl;
            temp = temp->next;
        }
    }

    void showFromEnd() const
    {
        if (empty())
        {
            cout << "List is empty." << endl;
            return;
        }

        cout << "From end:" << endl;
        DNode* temp = tail;
        while (temp != nullptr)
        {
            cout << "  " << temp->data << endl;
            temp = temp->prev;
        }
    }

    bool removeByValue(const string& value)
    {
        DNode* current = head;
        while (current != nullptr)
        {
            if (current->data == value)
            {
                if (current == head && current == tail)
                {
                    head = tail = nullptr;
                }
                else if (current == head)
                {
                    head = current->next;
                    head->prev = nullptr;
                }
                else if (current == tail)
                {
                    tail = current->prev;
                    tail->next = nullptr;
                }
                else
                {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                }
                delete current;
                return true;
            }
            current = current->next;
        }
        return false;
    }
};

void singlyMenu()
{
    SinglyLinkedList list;
    char choice = '0';

    do
    {
        cout << "\n=== Singly linked list menu ===" << endl;
        cout << "1 - Create list" << endl;
        cout << "2 - Show list" << endl;
        cout << "3 - Remove first element" << endl;
        cout << "4 - Remove element by key" << endl;
        cout << "5 - Remove last element" << endl;
        cout << "6 - Add element to begin" << endl;
        cout << "7 - Add element to end" << endl;
        cout << "8 - Add element after key" << endl;
        cout << "9 - Clear list" << endl;
        cout << "0 - Back to main menu" << endl;
        cout << "Choose: ";
        cin >> choice;
        clearInput();

        switch (choice)
        {
        case '1':
            list.createFromInput();
            break;
        case '2':
            list.show();
            break;
        case '3':
            cout << (list.removeFromBegin() ? "First element removed." : "List is empty.") << endl;
            break;
        case '4':
        {
            int key = readInt("Enter key to remove: ");
            cout << (list.removeByKey(key) ? "Element removed." : "Key not found.") << endl;
            break;
        }
        case '5':
            cout << (list.removeFromEnd() ? "Last element removed." : "List is empty.") << endl;
            break;
        case '6':
        {
            int value = readInt("Enter value: ");
            list.addToBegin(value);
            cout << "Element added to begin." << endl;
            break;
        }
        case '7':
        {
            int value = readInt("Enter value: ");
            list.addToEnd(value);
            cout << "Element added to end." << endl;
            break;
        }
        case '8':
        {
            int key = readInt("Enter key after which to insert: ");
            int value = readInt("Enter new value: ");
            cout << (list.addAfterKey(key, value) ? "Element inserted." : "Key not found.") << endl;
            break;
        }
        case '9':
            list.clear();
            cout << "List cleared." << endl;
            break;
        case '0':
            break;
        default:
            cout << "Unknown menu item." << endl;
        }
    } while (choice != '0');
}

void doublyMenu()
{
    DoublyLinkedList list;
    char choice = '0';

    do
    {
        cout << "\n=== Doubly linked list menu ===" << endl;
        cout << "1 - Create list" << endl;
        cout << "2 - Show from begin" << endl;
        cout << "3 - Show from end" << endl;
        cout << "4 - Remove node by surname" << endl;
        cout << "5 - Clear list" << endl;
        cout << "0 - Back to main menu" << endl;
        cout << "Choose: ";
        cin >> choice;
        clearInput();

        switch (choice)
        {
        case '1':
            list.createFromInput();
            break;
        case '2':
            list.showFromBegin();
            break;
        case '3':
            list.showFromEnd();
            break;
        case '4':
        {
            string value = readLine("Enter surname to delete: ");
            cout << (list.removeByValue(value) ? "Node removed." : "Surname not found.") << endl;
            break;
        }
        case '5':
            list.clear();
            cout << "List cleared." << endl;
            break;
        case '0':
            break;
        default:
            cout << "Unknown menu item." << endl;
        }
    } while (choice != '0');
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    char choice = '0';
    do
    {
        cout << "\n========================================" << endl;
        cout << "Dynamic data structures demo" << endl;
        cout << "1 - Singly linked list (task with menu)" << endl;
        cout << "2 - Doubly linked list (review + delete)" << endl;
        cout << "0 - Exit" << endl;
        cout << "Choose mode: ";
        cin >> choice;
        clearInput();

        switch (choice)
        {
        case '1':
            singlyMenu();
            break;
        case '2':
            doublyMenu();
            break;
        case '0':
            cout << "Program completed." << endl;
            break;
        default:
            cout << "Unknown menu item." << endl;
        }
    } while (choice != '0');

    return 0;
}
