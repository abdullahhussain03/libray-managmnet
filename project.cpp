#include <iostream>
#include "nlohmann/json.hpp"
#include <fstream>
#include <string>
#include "project.h"

using namespace std;

int main()
{
    int option;
    int logins;
    int exit = 1;

    cout << "WELCOME TO LIBRARY" << endl;
n:

    cout << "press 0 to signup" << endl
         << "press 1 to login" << endl;
    cin >> logins;

    if (logins == 0)
    {
        signup();
    }

    if (login() == true)
    {
        do
        {
            cout << "press 1 to add a new book " << endl
                 << "press 2 to see all books " << endl
                 << "press 3 to add more copies of the book" << endl
                 << "press 4 to find a book by name" << endl
                 << "press 5 to borrow a book" << endl
                 << "press 6 to return a book" << endl;
            cin >> option;
            if (option == 1)
            {
                add();
            }

            if (option == 2)
            {
                show();
            }

            if (option == 3)
            {
                copies_add();
            }

            if (option == 4)
            {
                find();
            }

            if (option == 5)
            {
                borrow();
            }

            if (option == 6)
            {
                returns();
            }

            cout << "PRESS 0 TO EXIT" << endl
                 << "PRESS 1 TO CONTINUE" << endl;
            cin >> exit;
        } while (exit != 0);
    }
    else
    {
        cout << "Login failed! Please try again." << endl;
        goto n;
    }
}
