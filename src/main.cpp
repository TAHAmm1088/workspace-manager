#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
using namespace std;

typedef struct Student
{
    int ID;
    string Name;
    int Friend_ID;
    int Enemy_ID;
} Student;

typedef struct Table
{
    int ID;
    int X;
    int Y;
    int Capacity;
    string type;
    vector<Student> people;
    int Waiting_queue;
    vector<Student> Waiting_people;
    int score;
} Table;

vector<Table> receive_table( string& file_path);
vector<Student> receive_student( string& file_path);
void show_table_info(int table_Id, vector<Table> table);
int absolute_value(int number);
int calculate_score(int F_I, int E_I, Table &it_table, vector<Table> tables);
void print_table(vector<Table> &tables);
void enter_student(int student_id, vector<Table> &tables, vector<Student> &student);
void reserve_table(int table_id, int student_id, vector<Table> &tables, vector<Student> &student);
void reserve_best_table(int student_id, vector<Table> &tables, vector<Student> &student);
int Replace_person(Table &it, int &friend_id);
int exit_student_people(int student_id, vector<Table> &tables);
int exit_student_waiting_people(int student_id, vector<Table> &tables);
bool operator==(const Student& a, const Student& b); 
void switch_student(int student_id, vector<Table> &tables, vector<Student> &students);
void enter_command(vector<Table> &tables, vector<Student> &student);

int main(int argc,char* argv[])
{
    string tables_file=argv[1];
    string student_file=argv[2];
    vector<Table> tables = receive_table(tables_file);
    vector<Student> student = receive_student(student_file);
    enter_command(tables, student);
    return 0;
}

vector<Table> receive_table( string& file_path)
{
    string ss;
    vector<Table> tables;
    ifstream file(file_path);
    getline(file, ss);
    while (getline(file, ss))
    {
        istringstream command(ss);
        Table table;
        command >> table.ID;
        command.ignore();

        command >> table.X;
        command.ignore();

        command >> table.Y;
        command.ignore();

        command >> table.Capacity;
        command.ignore();

        command >> table.type;
        table.Waiting_queue = 0;
        tables.push_back(table);
    }
    file.close();
    return tables;
}

vector<Student> receive_student( string& file_path)
{
    string ss;
    vector<Student> students;
    ifstream file(file_path);
    getline(file, ss);
    while (getline(file, ss))
    {
        istringstream command(ss);
        Student student;
        command >> student.ID;
        command.ignore();

        getline(command, student.Name, ',');

        command >> student.Friend_ID;
        command.ignore();

        command >> student.Enemy_ID;
        students.push_back(student);
    }
    file.close();
    return students;
}

void show_table_info(int table_Id, vector<Table> table)
{
    vector<Table>::iterator it = table.begin();

    for (it; it != table.end(); ++it)
    {
        sort(it->people.begin(), it->people.end(), [](Student &a, Student &b)
             { return a.Name < b.Name; });
        if (table_Id == it->ID)
        {
            cout << "Table ID: " << table_Id << endl;
            if (it->people.empty())
            {
                cout << "People at the table:";
            }
            else
            {
                cout << "People at the table: ";
                for (auto it_2 = it->people.begin(); it_2 != it->people.end(); ++it_2)
                {
                    if (it_2 == it->people.end() - 1)
                    {
                        cout << it_2->Name;
                    }
                    else
                    {
                        cout << it_2->Name << ", ";
                    }
                }
            }
            cout << endl;
            cout << "Table remaining capacity: " << it->Capacity << endl;
            cout << "Waiting queue length: " << it->Waiting_queue << endl;
            break;
        }
    }
}

int absolute_value(int number)
{
    return (number < 0) ? -number : number;
}

int calculate_score(int F_I, int E_I, Table &it_table, vector<Table> tables)
{
    vector<Table>::iterator it_tables = tables.begin();
    int Distance_enemy = 0, Distance_friend = 0, type_score;
    for (it_tables; it_tables != tables.end(); ++it_tables)
    {
        vector<Student>::iterator it_student = it_tables->people.begin();
        for (it_student; it_student != it_tables->people.end(); ++it_student)
        {
            if (it_student->ID == F_I)
            {
                Distance_friend = absolute_value(it_tables->X - it_table.X) + absolute_value(it_tables->Y - it_table.Y);
            }
            if (it_student->ID == E_I)
            {
                Distance_enemy = absolute_value(it_tables->X - it_table.X) + absolute_value(it_tables->Y - it_table.Y);
            }
        }
    }
    if (it_table.type == "window")
        type_score = 6;
    else if (it_table.type == "door")
        type_score = 4;
    else if (it_table.type == "middle")
        type_score = 2;
    return Distance_enemy - Distance_friend + type_score;
}

void print_table(vector<Table> &tables)
{
    vector<Table>::iterator it = tables.begin();
    for (it; it != tables.end(); ++it)
    {
        cout << "Table " << it->ID << ": " <<it->Capacity << " " << it->Waiting_queue << endl;
    }
}

void enter_student(int student_id, vector<Table> &tables, vector<Student> &student)
{
    int F_I, E_I;
    vector<Table>::iterator it_table = tables.begin();
    vector<Student>::iterator it_student = student.begin();
    for (it_student; it_student != student.end(); ++it_student)
    {
        if (it_student->ID == student_id)
        {
            F_I = it_student->Friend_ID;
            E_I = it_student->Enemy_ID;
            break;
        }
    }
    for (it_table; it_table != tables.end(); ++it_table)
    {
        it_table->score = calculate_score(F_I, E_I, *it_table, tables);
    }
    sort(tables.begin(), tables.end(), [](Table &a, Table &b)
        {
        if(a.score!=b.score)
        {
            return a.score > b.score;
        }
        else
        {
            return a.ID < b.ID;
        } });
}

void reserve_table(int table_id, int student_id, vector<Table> &tables, vector<Student> &student)
{
    vector<Student>::iterator it_student = student.begin();
    vector<Table>::iterator it_table = tables.begin();
    string name;
    for (it_student; it_student != student.end(); ++it_student)
    {
        if (it_student->ID == student_id)
        {
            name = it_student->Name;
            break;
        }
    }
    for (it_table; it_table != tables.end(); ++it_table)
    {
        if (it_table->ID == table_id)
        {
            break;
        }
    }
    if (it_table->Capacity > 0)
    {
        cout << name << " sits at table " << table_id << endl;
        it_table->Capacity--;
        it_table->people.push_back(*it_student);
    }
    else
    {
        cout << name << " enters the waiting queue of table " << it_table->ID << endl;
        it_table->Waiting_people.push_back(*it_student);
        it_table->Waiting_queue++;
    }
}

void reserve_best_table(int student_id, vector<Table> &tables, vector<Student> &student)
{
    vector<Student>::iterator it_student = student.begin();
    string name;
    for (it_student; it_student != student.end(); ++it_student)
    {
        if (it_student->ID == student_id)
        {
            name = it_student->Name;
            break;
        }
    }
    enter_student(student_id, tables, student);
    if (tables[0].Capacity > 0)
    {
        cout << name << " sits at table " << tables[0].ID << endl;
        tables[0].Capacity--;
        tables[0].people.push_back(*it_student);
    }
    else
    {
        cout << name << " enters the waiting queue of table " << tables[0].ID << endl;
        tables[0].Waiting_people.push_back(*it_student);
        tables[0].Waiting_queue++;
    }
}

int Replace_person(Table &it, int &friend_id)
{
    if (it.Waiting_queue > 0)
    {
        vector<Student>::iterator it_waiting = it.Waiting_people.begin();
        for (it_waiting; it_waiting != it.Waiting_people.end(); ++it_waiting)
        {
            if (it_waiting->ID == friend_id)
            {
                it.people.push_back(*it_waiting);
                it.Waiting_queue--;
                it.Capacity--;
                it_waiting = it.Waiting_people.erase(it_waiting);
                return 0;
            }
        }
        it.people.push_back(it.Waiting_people[0]);
        it.Waiting_queue--;
        it.Capacity--;
        it.Waiting_people.erase(it.Waiting_people.begin());
    }
    return -1;
}

int exit_student_people(int student_id, vector<Table> &tables)
{
    vector<Table>::iterator it = tables.begin();
    int friend_id;
    for (it; it != tables.end(); ++it)
    {
        vector<Student>::iterator it_people = it->people.begin();
        for (it_people; it_people != it->people.end();)
        {
            if (it_people->ID == student_id)
            {
                friend_id = it_people->Friend_ID;
                cout << it_people->Name << " exits!" << endl;
                it_people = it->people.erase(it_people);
                it->Capacity++;
                Replace_person(*it, friend_id);
                return 0;
            } 
            ++it_people;
        }
    }
    return -1;
}

int exit_student_waiting_people(int student_id, vector<Table> &tables)
{
    vector<Table>::iterator it = tables.begin();
    for (it = tables.begin();it != tables.end(); ++it)
    {
        vector<Student>::iterator it_waiting_people = it->Waiting_people.begin();
        for (it_waiting_people; it_waiting_people != it->Waiting_people.end();)
        {
            if (it_waiting_people->ID == student_id)
            {
                cout << it_waiting_people->Name << " exits!" << endl;
                it_waiting_people = it->Waiting_people.erase(it_waiting_people);
                it->Waiting_queue--;
                return 0;
            }
            ++it_waiting_people;
        }
    }
    return -1;
}

bool operator==(const Student& a, const Student& b) {
        return a.ID == b.ID;
}

void switch_student(int student_id, vector<Table> &tables, vector<Student> &students) {
    int friend_id;
    vector<Student>::iterator it_student = students.begin();
    for (it_student; it_student != students.end(); ++it_student) {
        if (it_student->ID == student_id) {
            friend_id = it_student->Friend_ID;
            break;
        }
    }
    Table* student_table = nullptr;
    Table* friend_table = nullptr;
    Student student, friend_student;
    for (auto &table : tables) {
        for (auto it_people = table.people.begin(); it_people != table.people.end(); ++it_people) {
            if (it_people->ID == student_id) {
                student_table = &table;
                student = *it_people;
            }
            if (it_people->ID == friend_id) {
                friend_table = &table;
                friend_student = *it_people;
            }
            if (student_table && friend_table) {
                break;
            }
        }
        if (student_table && friend_table) {
            break;
        }
    }

    if (student_table && friend_table) {
        auto it_student_pos = find(student_table->people.begin(), student_table->people.end(), student);
        auto it_friend_pos = find(friend_table->people.begin(), friend_table->people.end(), friend_student);

        if (it_student_pos != student_table->people.end() && it_friend_pos != friend_table->people.end()) {
            iter_swap(it_student_pos, it_friend_pos);
            cout << student.Name << " switches seats with " << friend_student.Name << "!" << endl;
        }
    }
}

void enter_command(vector<Table> &tables, vector<Student> &student)
{
    string ss;
    while (getline(cin, ss))
    {
        istringstream enter(ss);
        string command;
        enter >> command;
        if (command == "show_table_info")
        {
            int table_id;
            enter >> table_id;
            show_table_info(table_id, tables);
        }
        if (command == "enter")
        {
            int student_id;
            enter >> student_id;
            enter_student(student_id, tables, student);
            print_table(tables);
        }
        if (command == "reserve_table")
        {
            int student_id;
            enter >> student_id;
            int table_id;
            if (enter >> table_id)
            {
                reserve_table(table_id, student_id, tables, student);
            }
            else
            {
                reserve_best_table(student_id, tables, student);
            }
        }
        if (command == "exit")
        {
            int student_id;
            enter >> student_id;
            exit_student_people(student_id, tables);
            exit_student_waiting_people(student_id, tables);
        }
        if (command == "switch")
        {
            int student_id;
            enter >> student_id;
            switch_student(student_id,tables,student);
        }
    }
}
