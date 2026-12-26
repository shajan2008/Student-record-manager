#include <iostream>
#include <string>
//The Student Record Manager is a application of Linked List in C++.
struct Node
{
    std::string reg, Name, phone;
    Node* next;
};
//In the future all the records will be saved in the CSV file, as of now they are just a normal terminal based application.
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
    while(current->next != head)
    {
        std::cout << current->Name << ' ' << current->reg << ' ' << current->phone << std::endl; //This function is used to show all the items in the file
        current = current->next;
    }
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
    int n;
    Node* head = new Node;
    std::cout << "Enter the number of students record you want to enter : ";
    std::cin >> n;
    create(head, n);
    traverse(head);
}