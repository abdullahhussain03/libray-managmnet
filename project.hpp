#include <iostream>
#include "nlohmann/json.hpp"
#include <string>
#include <fstream>
using namespace std;
using json = nlohmann::json;

int number;
int current_index = 0;
int login_index = 0;
int borrow_index = 0;
int return_index = 0;
struct library
{
    string name;
    string author;
    int copies;
};

library books[100];

struct booksinfo
{
    int booksborrow;
    int user_index;
};
struct student
{
    string name;
    int phone;
    int index;
    int copies;
    booksinfo bookinfo[20];
};

student borrow_information[100];

json j = json::array();

bool login()
{
    string name;
    string gmail;
    bool password = false;

    cout << "enter your password" << endl;
    cin >> name;
    cout << "enter your gmail" << endl;
    cin >> gmail;

    ifstream file("login.json");

    if (!file.is_open())
    {
        cout << "Could not Open login file" << endl;
        return false;
    }

    json loginData;
    file >> loginData;
    file.close();

    // for (int i = 0; i < loginData.size(); i++)
    // {
    //     string name_saved = loginData["login"]["password"];
    //     string gmail_saved = loginData["login"]["gmail"];
    //      if (name_saved == name && gmail_saved == gmail)
    // {
    //     password = true;
    //     cout << "you have logged in successfully" << endl;
    // }
    // }
    if (loginData.is_array())
    {
        for (int i = 0; i < loginData.size(); i++)
        {
            string savedPassword = loginData[i]["login"]["password"];
            string savedGmail = loginData[i]["login"]["gmail"];

            if (savedPassword == name && savedGmail == gmail)
            {
                cout << "You have Logged in successfully!" << endl;
                password = true;
                break;
            }
        }
    }
    else if (loginData.is_object())
    {
        string savedPassword = loginData["login"]["password"];
        string savedGmail = loginData["login"]["gmail"];

        if (savedPassword == name && savedGmail == gmail)
        {
            cout << "You have logged in successfully!" << endl;
            password = true;
        }
    }
    return password;
}

void book()
{

    json j;

    cout << "enter number of books you want to enter" << endl;
    cin >> number;
    for (int i = 1; i <= number; i++)
    {
        cout << "Enter Name of book" << i << endl;
        cin >> books[i].name;

        cout << "Enter Name of author" << endl;
        cin >> books[i].author;

        cout << "Enter copies of book" << endl;
        cin >> books[i].copies;
    }

    ofstream booksInformation("BOOKS.json");

    if (booksInformation.is_open())
    {
        for (int i = 1; i <= number; i++)
        {
            json information = {
                {"ID", i},
                {"NAME", books[i].name},
                {"AUTHOR", books[i].author},
                {"COPIES", books[i].copies},
            };
            j.push_back(information);
        }

        booksInformation << j.dump(4);
        booksInformation.close();
        current_index++;
    }
}

void add()
{
    ifstream readFile("BOOKS.json");
    json j;

    if (readFile.is_open())
    {
        readFile >> j;
        readFile.close();
    }
    int next_id = j.size() + 1;

    ofstream writeFile("BOOKS.json");
    if (writeFile.is_open())
    {
        cout << "Enter Name of book" << endl;
        cin >> books[next_id].name;

        cout << "Enter Name of author" << endl;
        cin >> books[next_id].author;

        cout << "Enter copies of book" << endl;
        cin >> books[next_id].copies;

        json new_data = {
            {"ID", next_id},
            {"NAME", books[next_id].name},
            {"AUTHOR", books[next_id].author},
            {"COPIES", books[next_id].copies}};
        j.push_back(new_data);

        writeFile << j.dump(4);
        writeFile.close();
        current_index++;
    }
}

void show()
{

    ifstream see("BOOKS.json");
    json j;

    if (see.is_open())
    {
        see >> j;
        see.close();

        cout << j.dump(4);

        library show[100];
        for (int i = 0; i < j.size(); i++)
        {
            show[i].name = j[i]["NAME"];
            show[i].author = j[i]["AUTHOR"];
            show[i].copies = j[i]["COPIES"];
        }

        for (int i = 0; i < j.size(); i++)
        {
            cout << "ID :" << i + 1 << endl;
            cout << "NAME :" << show[i].name << endl;
            cout << "AUTHOR :" << show[i].author << endl;
            cout << "COPIES :" << show[i].copies << endl;
        }
    }
}

void signup()
{

    string gmail;
    string password;
    ifstream new_login("login.json");
    json j;

    if (new_login.is_open())
    {
        new_login >> j;
        new_login.close();
    }

    ofstream new_loginData("login.json");
    if (new_loginData.is_open())
    {
        if (!j.is_array())
        {
            json temp = j;
            j = json::array();
            j.push_back(temp);
        }
        cout << "enter your gamil" << endl;
        cin >> gmail;

        cout << "enter you password" << endl;
        cin >> password;

        json write = {
            {"login", {{"password", password}, {"gmail", gmail}}}};
        j.push_back(write);
        new_loginData << j.dump(4);
        new_loginData.close();
        cout << "Sign up successful!" << endl;
    }
    login_index++;
}

void find()
{
    string name;

    cout << "enter name of the book" << endl;
    cin >> name;

    ifstream book_find("BOOKS.json");

    if (book_find.is_open())
    {
        json finder;
        book_find >> finder;
        book_find.close();

        for (int i = 0; i < finder.size(); i++)
        {
            if (name == finder[i]["NAME"])
            {
                cout << "ID :" << i + 1 << endl;
                cout << "NAME :" << finder[i]["NAME"];
                cout << "AUTHOR :" << finder[i]["AUTHOR"];
                cout << "COPIES :" << finder[i]["COPIES"];
            }
        }
    }
}

void copies_add()
{
    int index;
    int copies;
    show();
p:
    cout << "enter the ID of the book" << endl;
    cin >> index;

    json o;
    ifstream id_check("BOOKS.json");
    if (id_check.is_open())
    {
        id_check >> o;
        id_check.close();
    }

    if (index > o.size())
    {
        cout << "INVALID BOOK ID!" << endl;
        goto p;
    }

    cout << "enter the number of copies you want to enter" << endl;
    cin >> copies;

    ifstream adds("BOOKS.json");

    if (adds.is_open())
    {
        json add_copies;
        adds >> add_copies;
        adds.close();

        if (index > 0 && index <= add_copies.size())
        {
            int current_copies = add_copies[index - 1]["COPIES"];

            int total_copies = current_copies + copies;

            add_copies[index - 1]["COPIES"] = total_copies;

            ofstream writeFile("BOOKS.json");
            writeFile << add_copies.dump(4);
            writeFile.close();
            cout << copies << " copies added successfully!" << endl;
        }
    }

    else
    {
        cout << "invalid id" << endl;
    }
}

void borrow()
{
    string name;
    int phone;
    int index;
    int copies;

    cout << "enter your name" << endl;
    cin >> borrow_information[borrow_index].name;
a:
    cout << "enter your phone number" << endl;
    cin >> borrow_information[borrow_index].phone;

    if (borrow_information[borrow_index].phone < 0 || borrow_information[borrow_index].phone > 9999999999)
    {
        cout << "INVALID PHONE NUMBER" << endl;
        goto a;
    }

    show();

b:
    cout << "enter the index of the book you want to borrow" << endl;
    cin >> borrow_information[borrow_index].index;

c:
    cout << "enter the number of copies you want to borrow" << endl;
    cin >> borrow_information[borrow_index].copies;

    ifstream readBooks("BOOKS.json");
    if (!readBooks.is_open())
    {
        cout << "Error: Could not open BOOKS.json!" << endl;
        return;
    }

    json booksData;
    readBooks >> booksData;
    readBooks.close();

    int bookIndex = borrow_information[borrow_index].index - 1;
    if (bookIndex < 0 || bookIndex >= booksData.size())
    {
        cout << "Invalid book ID" << endl;
        goto b;
    }
    int total_copies = booksData[bookIndex]["COPIES"];
    int borrow_copies = borrow_information[borrow_index].copies;

    if (borrow_copies > total_copies)
    {
        cout << "DONT HAVE ENOUGH COPIES" << endl;
        goto c;
    }

    booksData[bookIndex]["COPIES"] = total_copies - borrow_copies;

    ofstream writeBooks("BOOKS.json");
    writeBooks << booksData.dump(4);
    writeBooks.close();

    json students;
    ifstream in("STUDENT.json");
    if (in.is_open())
    {
        in >> students;
        in.close();
    }
    if (!students.is_array())
    {
        students = json::array();
    }

    json newBorrow = {
        {"Name", borrow_information[borrow_index].name},
        {"PHONE", borrow_information[borrow_index].phone},
        {"BOOK ID", borrow_information[borrow_index].index},
        {"COPIES BORROWED", borrow_information[borrow_index].copies}};

    students.push_back(newBorrow);

    ofstream out("STUDENT.json");
    out << students.dump(4);
    out.close();
}

void returns()
{
    string name;
    int id;
    int copie;
    int total_borrowBooks = 0;
    int return_borrowBooks = 0;
    int b_borrowed = 0;

    json j;
    ifstream out("STUDENT.json");
    if (out.is_open())
    {
        out >> j;
        out.close();
    }

    else
    {
        cout << "ERROR STUDENT JSON NOT FOUND" << endl;
    }
l:
    cout << "enter your name" << endl;
    cin >> name;

    bool found = false;
    for (int i = 0; i < j.size(); i++)
    {
        if (name == j[i]["Name"])
        {
            found = true;
            cout << j[i]["Name"] << endl;
            cout << j[i]["COPIES BORROWED"] << endl;
            cout << j[i]["BOOK ID"] << endl;
            cout << j[i]["PHONE"] << endl;
        }
    }

    if (!found)
    {
        cout << "NO USER FOUND OF THIS NAME" << endl;
        goto l;
    }

    show();
r:
h:
    cout << "enter the id of book you want to return" << endl;
    cin >> id;

k:
    cout << "enter the number of copies you want to return" << endl;
    cin >> copie;

    json i;
    ifstream id_check("STUDENT.json");
    if (id_check.is_open())
    {
        id_check >> i;
        id_check.close();
    }

    for (int n = 0; n < i.size(); n++)
    {
        if (name == i[n]["Name"])
        {
            b_borrowed = i[n]["BOOK ID"];
        }
    }

    if (id != b_borrowed)
    {
        cout << "INVALID BOOK ID!" << endl;
        goto r;
    }

    json J;
    ifstream return_copie("BOOKS.json");
    if (return_copie.is_open())
    {
        return_copie >> J;
        return_copie.close();
    }

    else
    {
        cout << "ERROR BOOKS.JSON NOT FOUND" << endl;
    }

    if (id > J.size())
    {
        cout << "Invalid book ID" << endl;
        goto h;
    }

    for (int i = 0; i < j.size(); i++)
    {
        // string sName = j[i]["Name"];
        // int bookId = j[i]["BOOK ID"];
        if (j[i]["Name"] == name && j[i]["BOOK ID"] == id)
        {
            int borrowed = j[i]["COPIES BORROWED"];
            if (copie > borrowed)
            {
                cout << "You cannot return more copies than borrowed!" << endl;
                goto k;
            }
            j[i]["COPIES BORROWED"] = borrowed - copie;

            int current_copie = J[id - 1]["COPIES"];
            J[id - 1]["COPIES"] = current_copie + copie;

            json newStudents = json::array();
            if (j[i].contains("COPIES BORROWED") && (int)j[i]["COPIES BORROWED"] == 0)
            {
                json newStudents = json::array();
                for (int k = 0; k < j.size(); ++k)
                    if (j[k]["COPIES BORROWED"] > 0)
                        newStudents.push_back(j[k]);
                j = newStudents;
            }
        }
    }

    ofstream student_data("STUDENT.json");
    if (student_data.is_open())
    {
        student_data << j.dump(4);
        student_data.close();
    }

    ofstream book_data("BOOKS.json");
    if (book_data)
    {
        book_data << J.dump(4);
        book_data.close();
    }
}