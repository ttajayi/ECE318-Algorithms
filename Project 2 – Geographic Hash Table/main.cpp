#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cmath>
using namespace std;


int string_to_int(string s)
{
    int number = 0;

    for (int n = 0; n < s.length(); n+=1)
    {
        if (s[n] >= '0' && s[n] <= '9')
        {
            number = number * 10 + (s[n] - '0');
        }
    }

    return number;
}


double string_to_double(string s)
{
    double number = 0.0;
    double decimal_place = 0.1;

    bool decimal_found = false;
    bool negative = false;

    for (int n = 0; n < s.length(); n+=1)
    {
        if (s[n] == '-')
        {
            negative = true;
        }
        else if (s[n] == '.')
        {
            decimal_found = true;
        }
        else if (s[n] >= '0' && s[n] <= '9')
        {
            int digit = s[n] - '0';

            if (decimal_found == false)
            {
                number = number * 10 + digit;
            }
            else
            {
                number = number + digit * decimal_place;
                decimal_place = decimal_place / 10;
            }
        }
    }

    if (negative == true)
    {
        number = -number;
    }

    return number;
}


string trim_right(string s)
{
    while (s.length() > 0 && s[s.length() - 1] == ' ')
    {
        s.erase(s.length() - 1, 1);
    }

    return s;
}


class Place
{
public:

    int id;
    string state;
    string name;
    int population;
    double area;
    double latitude;
    double longitude;
    int road_ID;
    double road_distance;


    Place()
    {
        id = 0;
        state = "";
        name = "";
        population = 0;
        area = 0;
        latitude = 0;
        longitude = 0;
        road_ID = 0;
        road_distance = 0;
    }


    void display()
    {
        cout << endl;
        cout << "Place Name: " << name << endl;
        cout << "State: " << state << endl;
        cout << "ID: " << id << endl;
        cout << "Population: " << population << endl;

        cout << fixed << setprecision(6);

        cout << "Area: " << area << " square miles" << endl;
        cout << "Latitude: " << latitude << endl;
        cout << "Longitude: " << longitude << endl;

        cout << "Closest Road ID: " << road_ID << endl;

        cout << setprecision(4);
        cout << "Distance to Road: " << road_distance << " miles" << endl;
    }
};


class Node
{
public:
    Place data;
    Node * next;

    Node(Place p)
    {
        data = p;
        next = NULL;
    }
};


class hash_table
{
private:
    static const int table_size = 1009;

    Node * table[table_size];


public:
    hash_table()
    {
        for (int n = 0; n < table_size; n+=1)
        {
            table[n] = NULL;
        }
    }


    int hash_function(string name)
    {
        unsigned int hash = 0;

        for (int n = 0; n < name.length(); n+=1)
        {
            hash = hash * 31 + name[n];
        }

        return hash % table_size;
    }


    void insert(Place p)
    {
        int index = hash_function(p.name);
        Node * new_node = new Node(p);
        new_node->next = table[index];
        table[index] = new_node;
    }

    Node * search(string name)
    {
        int index = hash_function(name);
        return table[index];
    }
};


class State
{
public:
    string abbreviation;
    string full_name;

    State()
    {
        abbreviation = "";
        full_name = "";
    }
};


string state_name(State states[], int state_count, string abbreviation)
{
    for (int n = 0; n < state_count; n+=1)
    {
        if (states[n].abbreviation == abbreviation)
        {
            return states[n].full_name;
        }
    }

    return abbreviation;
}


void read_states(State states[], int & state_count)
{
    ifstream input;
    input.open("states.txt");

    if (!input)
    {
        cout << "Couldn't open states.txt file :(" << endl;
        return;
    }

    string line;
    state_count = 0;


    while (getline(input, line))
    {
        if (line.length() >= 3)
        {
            states[state_count].abbreviation = line.substr(0, 2);
            states[state_count].full_name = line.substr(3);
            state_count+=1;
        }
    }

    input.close();
}


void read_places(hash_table & table)
{
    ifstream input;
    input.open("named-places.txt");

    if (!input)
    {
        cout << "Couldn't open named-places.txt file :(" << endl;
        return;
    }

    string line;

    while (getline(input, line))
    {
        if (line.length() >= 114)
        {
            Place p;

            p.id = string_to_int(line.substr(0, 8));
            p.state = line.substr(8, 2);
            p.name = trim_right(line.substr(10, 50));
            p.population = string_to_int(line.substr(60, 7));
            p.area = string_to_double(line.substr(67, 13));
            p.latitude = string_to_double(line.substr(80, 10));
            p.longitude = string_to_double(line.substr(90, 11));
            p.road_ID = string_to_int(line.substr(101, 5));
            p.road_distance = string_to_double(line.substr(106, 8));

            table.insert(p);
        }
    }

    input.close();
}


int main()
{
    hash_table places;
    State states[100];
    int state_count = 0;

    read_states(states, state_count);
    read_places(places);

	cout << "Hello! Hola! Bonjour! Hallo! Ciao! Ni hao! Konnichiwa! Namaste! Ola! Privet!" << endl << endl;
    cout << "Welcome to the Place Database" << endl << endl;
    cout << "_______________________________________________________________________________________________________________________" << endl;

    string search_name;

    while (true)
    {
        cout << endl;
        cout << "Enter a place name (or type q to quit)" << endl;

        getline(cin, search_name);


        if (search_name == "q")
        {
            break;
        }


        Node * current = places.search(search_name);


        int match_count = 0;

        Node * temp = current;


        while (temp != NULL)
        {
            if (temp->data.name == search_name)
            {
                match_count+=1;
            }

            temp = temp->next;
        }


        if (match_count == 0)
        {
            cout << endl;
            cout << "Hmmm place not found" << endl;
        }


        else
        {
            cout << endl;
            cout << search_name<< " was found in:" << endl;
            temp = current;

            int number = 1;

            while (temp != NULL)
            {
                if (temp->data.name == search_name)
                {
                    cout << number << ". ";
                    cout << state_name(states, state_count, temp->data.state);
                    cout << endl;
                    number+=1;
                }

                temp = temp->next;
            }


            int choice;

            cout << endl;
            cout << "Select a state (type in the corresponding number): ";
            cin >> choice;

            cin.ignore(1000, '\n');


            if (choice < 1 || choice > match_count)
            {
                cout << "Invalid choice" << endl;
            }

            else
            {
                temp = current;

                int current_match = 1;


                while (temp != NULL)
                {
                    if (temp->data.name == search_name)
                    {
                        if (current_match == choice)
                        {
                            temp->data.display();

                            break;
                        }

                        current_match+=1;
                    }

                    temp = temp->next;
                }
            }
        }
    }


    cout << endl;
    cout << "Goodbye! Adios! Au revoir! Tschuss! Ciao! Zaijian! Sayonara! Poka! Annyeong! Tchau! Alvida!" << endl;
}
