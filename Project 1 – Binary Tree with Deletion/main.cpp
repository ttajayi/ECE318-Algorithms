#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;


struct Person
{
    string last_name;
    string first_name;
    string state;
    string zip;
    int birth_year;
    string birth_month;
    string birth_day;
    string password;
    double balance;
    string ssn;
};


struct Node
{
    Person person;
    Node * left;
    Node * right;

    Node(const Person * p)
    {
        person = *p;
        left = nullptr;
        right = nullptr;
    }
};


int compare_people(const Person * a, const Person * b)
{
    if (a->last_name < b->last_name)
    {
        return -1;
    }

    if (a->last_name > b->last_name)
    {
        return 1;
    }

    if (a->first_name < b->first_name)
    {
        return -1;
    }

    if (a->first_name > b->first_name)
    {
        return 1;
    }

    return 0;
}


Node * insert(Node * root, const Person * p)
{
    if (root == nullptr)
    {
        return new Node(p);
    }

    int result = compare_people(p, &root->person);

    if (result < 0)
    {
        root->left = insert(root->left, p);
    }
    else if (result > 0)
    {
        root->right = insert(root->right, p);
    }
    else
    {
        return root;
    }

    return root;
}


void print_person(const Person * p, ostream & out)
{
    out << p->last_name << " "
        << p->first_name << " "
        << p->state << " "
        << p->zip << " "
        << p->birth_year << " "
        << p->birth_month << " "
        << p->birth_day << " "
        << p->password << " "
        << fixed << setprecision(2)
        << p->balance << " "
        << p->ssn << '\n';
}


Node * find_person(Node * root, string first_name,
                   string last_name)
{
    if (root == nullptr)
    {
        return nullptr;
    }

    Person target;

    target.first_name = first_name;
    target.last_name = last_name;

    int result = compare_people(&target, &root->person);

    if (result == 0)
    {
        return root;
    }

    if (result < 0)
    {
        return find_person(root->left, first_name, last_name);
    }

    return find_person(root->right, first_name, last_name);
}


void family(Node * root, string last_name, bool & found)
{
    if (root == nullptr)
    {
        return;
    }

    if (root->person.last_name < last_name)
    {
        family(root->right, last_name, found);
    }
    else if (root->person.last_name > last_name)
    {
        family(root->left, last_name, found);
    }
    else
    {
        family(root->left, last_name, found);

        print_person(&root->person, cout);

        found = true;

        family(root->right, last_name, found);
    }
}


void find_first_name(Node * root, string first_name,
										bool & found)
{
    if (root == nullptr)
    {
        return;
    }

    find_first_name(root->left, first_name, found);

    if (root->person.first_name == first_name)
    {
        print_person(&root->person, cout);

        found = true;
    }

    find_first_name(root->right, first_name, found);
}


bool older(const Person * a, const Person * b)
{
    if (a->birth_year < b->birth_year)
    {
        return true;
    }

    if (a->birth_year > b->birth_year)
    {
        return false;
    }

    if (a->birth_month < b->birth_month)
    {
        return true;
    }

    if (a->birth_month > b->birth_month)
    {
        return false;
    }

    if (a->birth_day < b->birth_day)
    {
        return true;
    }

    return false;
}


void find_oldest(Node * root, const Person * & oldest)
{
    if (root == nullptr)
    {
        return;
    }

    find_oldest(root->left, oldest);

    if (oldest == nullptr)
    {
        oldest = &root->person;
    }
    else if (older(&root->person, oldest))
    {
        oldest = &root->person;
    }

    find_oldest(root->right, oldest);
}


Node * remove_smallest(Node * & root)
{
    if (root->left == nullptr)
    {
        Node * smallest = root;

        root = root->right;

        smallest->right = nullptr;

        return smallest;
    }

    return remove_smallest(root->left);
}


Node * delete_person(Node * root, string first_name,
                     string last_name, bool & deleted)
{
    if (root == nullptr)
    {
        return nullptr;
    }

    Person target;

    target.first_name = first_name;
    target.last_name = last_name;

    int result = compare_people(&target, &root->person);

    if (result < 0)
    {
        root->left = delete_person(root->left,
                                   first_name,
                                   last_name,
                                   deleted);
    }
    else if (result > 0)
    {
        root->right = delete_person(root->right,
                                    first_name,
                                    last_name,
                                    deleted);
    }
    else
    {
        deleted = true;

        if (root->left == nullptr)
        {
            Node * temp = root->right;

            delete root;

            return temp;
        }

        if (root->right == nullptr)
        {
            Node * temp = root->left;

            delete root;

            return temp;
        }

        Node * replacement = remove_smallest(root->right);

        replacement->left = root->left;
        replacement->right = root->right;

        delete root;

        return replacement;
    }

    return root;
}


void save_tree(Node * root, ofstream & out)
{
    if (root == nullptr)
    {
        return;
    }

    print_person(&root->person, out);

    save_tree(root->left, out);
    save_tree(root->right, out);
}


bool save_file(Node * root, string filename)
{
    ofstream out(filename.c_str());

    if (!out)
    {
        return false;
    }

    save_tree(root, out);

    out.close();

    return !out.fail();
}


int count_nodes(Node * root)
{
    if (root == nullptr)
    {
        return 0;
    }

    return 1
           + count_nodes(root->left)
           + count_nodes(root->right);
}


int tree_height(Node * root)
{
    if (root == nullptr)
    {
        return 0;
    }

    int left_height = tree_height(root->left);
    int right_height = tree_height(root->right);

    if (left_height > right_height)
    {
        return 1 + left_height;
    }

    return 1 + right_height;
}


bool check_tree(Node * root, const Person * & previous)
{
    if (root == nullptr)
    {
        return true;
    }

    if (!check_tree(root->left, previous))
    {
        return false;
    }

    if (previous != nullptr)
    {
        if (compare_people(previous, &root->person) >= 0)
        {
            return false;
        }
    }

    previous = &root->person;

    return check_tree(root->right, previous);
}


void show_children(Node * root)
{
    if (root->left != nullptr)
    {
        cout << "Left child: "
             << root->left->person.first_name << " "
             << root->left->person.last_name << endl;
    }
    else
    {
        cout << "Left child: None" << endl;
    }

    if (root->right != nullptr)
    {
        cout << "Right child: "
             << root->right->person.first_name << " "
             << root->right->person.last_name << endl;
    }
    else
    {
        cout << "Right child: None" << endl;
    }
}


void delete_tree(Node * root)
{
    if (root == nullptr)
    {
        return;
    }

    delete_tree(root->left);
    delete_tree(root->right);

    delete root;
}


int main()
{
    Node * root = nullptr;

    string filename;

    cout << "Enter database filename: ";

    if (!(cin >> filename))
    {
        return 1;
    }

    ifstream in(filename.c_str());

    if (!in)
    {
        cout << "Couldn't open file :(" << endl;

        return 1;
    }

    Person p;

    while (in >> p.last_name
              >> p.first_name
              >> p.state
              >> p.zip
              >> p.birth_year
              >> p.birth_month
              >> p.birth_day
              >> p.password
              >> p.balance
              >> p.ssn)
    {
        root = insert(root, &p);
    }

    in.close();

    string command;

    while (cin >> command)
    {
        if (command == "FIND")
        {
            string first_name;
            string last_name;

            if (!(cin >> first_name >> last_name))
            {
                break;
            }

            Node * result = find_person(root,
                                        first_name,
                                        last_name);

            if (result != nullptr)
            {
                print_person(&result->person, cout);
            }
            else
            {
                cout << "Sorry, person not found."
                     << endl;
            }
        }

        else if (command == "FAMILY")
        {
            string last_name;

            if (!(cin >> last_name))
            {
                break;
            }

            bool found = false;

            family(root, last_name, found);

            if (!found)
            {
                cout << "Sorry, person not found."
                     << endl;
            }
        }

        else if (command == "FIRST")
        {
            string first_name;

            if (!(cin >> first_name))
            {
                break;
            }

            bool found = false;

            find_first_name(root, first_name, found);

            if (!found)
            {
                cout << "Sorry, person not found."
                     << endl;
            }
        }

        else if (command == "OLDEST")
        {
            const Person * oldest = nullptr;

            find_oldest(root, oldest);

            if (oldest != nullptr)
            {
                cout << oldest->first_name << " "
                     << oldest->last_name << " "
                     << oldest->zip << endl;
            }
            else
            {
                cout << "Database is empty." << endl;
            }
        }

        else if (command == "SAVE")
        {
            string save_name;

            if (!(cin >> save_name))
            {
                break;
            }

            if (save_file(root, save_name))
            {
                cout << "File saved successfully."
                     << endl;
            }
            else
            {
                cout << "Couldn't save file :<"
                     << endl;
            }
        }

        else if (command == "DELETE")
        {
            string first_name;
            string last_name;

            if (!(cin >> first_name >> last_name))
            {
                break;
            }

            bool deleted = false;

            root = delete_person(root,
                                 first_name,
                                 last_name,
                                 deleted);

            if (deleted)
            {
                cout << "Done!" << endl;
            }
            else
            {
                cout << "Sorry, person not found."
                     << endl;
            }
        }

        else if (command == "COUNT")
        {
            cout << count_nodes(root) << endl;
        }

        else if (command == "HEIGHT")
        {
            cout << "Tree height: "
                 << tree_height(root) << endl;
        }

        else if (command == "CHECK")
        {
            const Person * previous = nullptr;

            if (check_tree(root, previous))
            {
                cout << "Tree is correctly ordered."
                     << endl;
            }
            else
            {
                cout << "Tree is incorrectly ordered."
                     << endl;
            }
        }

        else if (command == "CHILDREN")
        {
            string first_name;
            string last_name;

            if (!(cin >> first_name >> last_name))
            {
                break;
            }

            Node * result = find_person(root,
                                        first_name,
                                        last_name);

            if (result != nullptr)
            {
                show_children(result);
            }
            else
            {
                cout << "Sorry, person not found."
                     << endl;
            }
        }

        else if (command == "ROOT")
        {
            if (root != nullptr)
            {
                cout << root->person.first_name << " "
                     << root->person.last_name << endl;
            }
            else
            {
                cout << "Database is empty." << endl;
            }
        }

        else if (command == "EXIT")
        {
            break;
        }

        else
        {
            cout << "Invalid command." << endl;
        }
    }

    delete_tree(root);

    return 0;
}
