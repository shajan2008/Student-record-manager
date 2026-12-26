#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <vector>
//The Student Record Manager is a application of Linked List in C++.
struct Node
{
    std::string reg, Name, phone;
    Node* next;
};
std::vector<std::string> splitCsv(const std::string& line)
{
    std::vector<std::string> fields(1);
    bool quoted = false;
    for (std::size_t i = 0; i < line.size(); i++)
    {
        char c = line[i];
        if (c == '"' && quoted && i + 1 < line.size() && line[i + 1] == '"')
        {
            fields.back() += '"';
            i++;
        }
        else if (c == '"') quoted = !quoted;
        else if (c == ',' && !quoted) fields.push_back("");
        else if (c != '\r') fields.back() += c;
    }
    return fields;
}

Node* loadFromCsv(const std::string& filename)
{
    std::ifstream file(filename);
    std::string line;
    std::getline(file, line); // skip the header

    Node* head = nullptr;
    Node* tail = nullptr;
    while (std::getline(file, line))
    {
        std::vector<std::string> f = splitCsv(line);
        if (f.size() != 3) continue;

        Node* node = new Node{f[0], f[1], f[2], nullptr};
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
        tail->next = head;
    }
    return head; // nullptr if nothing was loaded
}
//CSV File section
std::string csvField(const std::string& s)
{
    std::string out = "\"";
    for(char c : s)
    {
        if(c == '"') out += '"';
        out += c;
    }
    return out + "\"";
}

void saveToCsv(Node* head, std::string& filename)
{
    std::ofstream file(filename);
    if(!file)
    {
        std::cerr << "Could not open!!!" << filename << std::endl;
        return;
    }

    file << "RegisterNumber,Name,Phone\n";

    if(head != nullptr)
    {
        const Node* curr = head;
        do
        {
            file << csvField(curr->reg) << ',' << csvField(curr->Name) << ',' << csvField(curr->phone) << '\n';
            curr = curr->next;
        } while (curr != head);
    }
    std::cout << "Saved to " << filename << std::endl;
}
void create(Node* head, int n)
{
    head->next = head; //This is a circular linked list.
    if(n <= 0 || head==nullptr) return;
    Node* curr = new Node;
    curr = head;
    for(int i = 0; i < n; i++)
    {
        std::cout << "Enter the Register number of the student : ";
        std::cin >> curr->reg;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter the Name of the student : ";
        std::getline(std::cin, curr->Name);
        std::cout << "Enter the Phone number of the student : ";
        std::cin >> curr->phone;
        if(i+1 < n)
        {
            curr->next = new Node;
            curr = curr->next;
        }
        else
            curr->next = head;
    }
    std::cout << "Records entered successfully!!!" << std::endl;
}

void traverse(Node* head)
{
    Node* current = new Node;
    current = head;
    do{
        std::cout << current->Name << ' ' << current->reg << ' ' << current->phone << std::endl; //This function is used to show all the items in the file
        current = current->next;
    }while(current->next != head);
}

void insert(Node* head)
{
    Node* curr = new Node;
    int opt;
    curr = head;
    std::cout << "Where do you want to insert the record" << std::endl;
    std::cout << "\n1.Front\n2.Custom\n3.Delete" << std::endl;
    std::cin >> opt;
    if(opt == 1)
    {
        Node* temp = new Node;
        std::cout << "Enter the Register number of the student : ";
        std::cin >> temp->reg;
        std::cout << "Enter the Name of the student : ";
        std::cin >> temp->Name;
        std::cout << "Enter the Phone number of the student : ";
        std::cin >> temp->phone;
        temp->next = head;
        while (curr->next != head)
            curr = curr->next;
        curr->next = temp;
    }
    else if(opt == 2)
    {
        int pos;
        std::cout << "In which position do you want to insert : ";
        std::cin >> pos;
        Node* temp = new Node;
        Node* dumb = new Node;
        std::cout << "Enter the Register number of the student : ";
        std::cin >> temp->reg;
        std::cout << "Enter the Name of the student : ";
        std::cin >> temp->Name;
        std::cout << "Enter the Phone number of the student : ";
        std::cin >> temp->phone;
        for(int i = 0; i < pos; i++)
        curr = curr->next;
        dumb = curr->next;
        curr->next = temp;
        temp->next = dumb;
    }
    else if(opt == 3)
    {
        while(curr->next != head)
            curr = curr->next;
        Node* temp = new Node;
        std::cout << "Enter the Register number of the student : ";
        std::cin >> temp->reg;
        std::cout << "Enter the Name of the student : ";
        std::cin >> temp->Name;
        std::cout << "Enter the Phone number of the student : ";
        std::cin >> temp->phone;
        curr->next = temp;
        temp->next = head;
    }
    else
        std::cout << "Please enter a valid option!!!" << std::endl;
}

int main()
{
    Node* head = new Node;
    int n, opt;
    std::cout << "===========================================================================" << std::endl;
    std::cout << "                                 MAIN MENU                                 " << std::endl;
    std::cout << "===========================================================================" << std::endl;
    std::cout << "1.Create a new File\n2.Modify an existing file\n3.Exit\n";
    std::cin >> opt;

    std::string filename = "students.csv";

    if (opt == 1)
    {
        std::cout << "Enter the number of students : ";
        std::cin >> n;
        if (n > 0)
        {
            create(head, n);
            saveToCsv(head, filename);
        }
    }
    else if (opt == 2)
    {
        head = loadFromCsv(filename);
        if (head == nullptr)
            std::cout << "No records found" << std::endl;
        else
        {
            insert(head);
            saveToCsv(head, filename);
            traverse(head);
        }
    }
}