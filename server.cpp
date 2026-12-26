#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <vector>
#include "httplib.h"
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

// Stops typed text from being read as HTML
std::string escapeHtml(const std::string& s)
{
    std::string out;
    for (char c : s)
    {
        if (c == '<') out += "&lt;";
        else if (c == '>') out += "&gt;";
        else if (c == '&') out += "&amp;";
        else out += c;
    }
    return out;
}

const std::string STYLE = R"css(
<style>
  body { font-family: -apple-system, Arial, sans-serif; background: #f4f6f8; color: #222; margin: 0; padding: 40px 16px; }
  .card { max-width: 760px; margin: auto; background: white; padding: 28px; border-radius: 12px; box-shadow: 0 4px 16px rgba(0,0,0,0.08); }
  h1 { margin-top: 0; }
  form { display: flex; flex-wrap: wrap; gap: 8px; margin-bottom: 24px; }
  input { flex: 1; min-width: 160px; padding: 10px; border: 1px solid #ccd2d8; border-radius: 6px; }
  button { padding: 10px 20px; border: none; border-radius: 6px; background: #2563eb; color: white; cursor: pointer; }
  button:hover { background: #1d4ed8; }
  table { width: 100%; border-collapse: collapse; }
  th, td { text-align: left; padding: 10px; border-bottom: 1px solid #e5e7eb; }
  th { background: #eef2ff; }
  tr:hover td { background: #f9fafb; }
</style>
)css";


int main()
{
    std::string filename = "students.csv";
    Node* head = loadFromCsv(filename);
    httplib::Server server;

    server.Get("/", [&](const httplib::Request&, httplib::Response& res) {
        std::string page =
            "<!DOCTYPE html><meta charset='utf-8'>"
            "<meta name='viewport' content='width=device-width, initial-scale=1'>"
            "<title>Student Records</title>" + STYLE +
            "<div class='card'><h1>Student Records</h1>"
            "<form method='post' action='/add'>"
            "<input name='reg' placeholder='Register number' required>"
            "<input name='name' placeholder='Name' required>"
            "<input name='phone' placeholder='Phone' required>"
            "<button>Add</button></form>"
            "<table><tr><th>Reg</th><th>Name</th><th>Phone</th></tr>";

        if (head != nullptr)
        {
            Node* curr = head;
            do {
                page += "<tr><td>" + escapeHtml(curr->reg) + "</td><td>"
                      + escapeHtml(curr->Name) + "</td><td>"
                      + escapeHtml(curr->phone) + "</td></tr>";
                curr = curr->next;
            } while (curr != head);
        }
        res.set_content(page + "</table></div>", "text/html");
    });

    server.Post("/add", [&](const httplib::Request& req, httplib::Response& res) {
        Node* node = new Node{req.get_param_value("reg"),
                              req.get_param_value("name"),
                              req.get_param_value("phone"), nullptr};
        if (head == nullptr)
        {
            head = node;
            node->next = node;
        }
        else
        {
            Node* tail = head;
            while (tail->next != head) tail = tail->next;
            tail->next = node;
            node->next = head;
        }
        saveToCsv(head, filename);
        res.set_redirect("/");
    });

    std::cout << "Open http://localhost:8080" << std::endl;
    server.listen("localhost", 8080);
}